# C++ Networking & Systems Programming Lab

A hands-on C++20 project exploring native socket programming, inter-process communication (IPC), concurrent server architecture and resource management. It combines a reusable networking library with small executable examples that demonstrate TCP and UDP communication.

The project is under active development. Its focus is understanding operating-system networking primitives and their engineering trade-offs rather than providing a production-ready framework.

## Implemented features

- IPv4 TCP client/server communication with concurrent client connections.
- UDP unicast and multicast communication, including multiple multicast receivers on the same host.
- RAII-based socket and thread abstractions with move-only resource ownership.
- Application-level TCP message framing and handling of partial sends and receives.
- Event-driven TCP connection lifecycle using mutexes, condition variables and an event queue.
- Coordinated TCP server shutdown initiated by SIGINT on Linux.
- Common and protocol-specific socket configuration with input validation and exception-based error reporting.
- Platform-specific source files for Linux and Windows socket APIs, selected through CMake. Linux is the primary tested platform.

## Project structure

```text
common/                 Shared networking library
  Socket.*              Base socket ownership and common configuration
  SocketPlatform.*      Platform types, constants and function declarations
  SocketPlatformLinux.cpp
  SocketPlatformWindows.cpp
  NetworkRuntime*       Platform networking initialization
  tcp/                  TCP socket operations and message protocol
  udp/                  UDP socket operations and multicast membership
  utils/                RAII thread wrapper and shutdown handling
tcp_server/             Multithreaded TCP echo server
tcp_client/             Protocol-aware TCP client
udp_sender/             UDP unicast sender
udp_receiver/           UDP unicast receiver
multicast_sender/       UDP multicast sender
multicast_receiver/     UDP multicast receiver
```

## TCP architecture

The server uses blocking socket I/O with a dedicated accept thread, a worker thread per connection and a central event consumer. Connection lifecycle events are separate from application message processing.

```mermaid
flowchart TD
    C[Multiple TCP clients] <-->|Framed messages| W[ClientConnection workers]
    C -->|New connections| A[Accept thread]
    A -->|ClientAccepted + TcpSocket| Q[Server event queue]
    W -->|ClientDisconnected + thread ID| Q
    S[SIGINT handler] -->|ShutdownRequested| Q
    Q -->|mutex + condition variable| M[Main server event loop]
    M -->|Create / erase| R[Connection registry]
    R -->|Owns unique_ptr| W
```

| Thread | Responsibility |
| --- | --- |
| Main server thread | Consume lifecycle events and manage the connection registry |
| Accept thread | Accept incoming connections and publish acceptance events |
| Client worker | Receive application messages, send echo responses and report disconnection |
| Linux signal thread | Wait for SIGINT using `sigwait()` and request shutdown |

### Synchronization and ownership

The event queue follows a multiple-producer, single-consumer design. Producers publish events under a mutex and notify the consumer after releasing the lock. The consumer waits on a condition variable, rechecking the queue after waking to handle spurious wakeups.

The main thread exclusively modifies the connection registry. Accepted sockets are moved into events and then into `ClientConnection` objects. The registry owns connections through `std::unique_ptr`; worker threads notify the server through injected callbacks instead of directly modifying the registry.

Connections are non-copyable and non-movable, keeping their address stable while workers capture `this`. RAII thread destruction joins workers before their dependent members are destroyed.

### Application-level message protocol

TCP is an ordered byte stream and does not preserve application message boundaries. The protocol uses a four-byte unsigned length prefix in network byte order followed by the message payload.

```text
+----------------------+---------------------------+
| uint32_t length      | Payload (length bytes)    |
| Network byte order   | Maximum: 64 KiB           |
+----------------------+---------------------------+
```

`SendAll()` and `RecvAll()` repeat socket operations until the requested data has been transferred or an error occurs. The protocol validates message lengths and distinguishes orderly closure before a new frame from premature closure during a frame.

### Graceful shutdown (Linux)

SIGINT is blocked and handled synchronously by a dedicated signal-waiting thread. The shutdown callback publishes a `ShutdownRequested` event. The server marks shutdown as requested, calls `Shutdown()` on the listening and connected sockets to interrupt blocking operations, clears the connection registry and joins the relevant worker and accept threads through RAII.

This path has been exercised during local development; comprehensive shutdown-race and error-path testing remains future work.

## UDP communication

`UdpSocket` provides `SendTo()` and `RecvFrom()` for datagram communication. The receive result includes the sender's IPv4 address, port and received byte count.

### Unicast

The unicast example sends datagrams to a receiver at `127.0.0.1:9001`. Unlike TCP, UDP preserves datagram boundaries and does not require establishing a connection. Delivery and ordering are not guaranteed.

### Multicast

The multicast example uses group `239.255.0.1` and port `9001`. Each receiver enables address reuse before binding to `0.0.0.0:9001`, then joins the group through a system-selected interface. The sender sends directly to the group address without joining it.

```mermaid
flowchart LR
    S[UDP sender] --> G[239.255.0.1:9001]
    G --> R1[Receiver 1]
    G --> R2[Receiver 2]
    G --> R3[Receiver 3]
```

`JoinMulticastGroup()` and `LeaveMulticastGroup()` use `IP_ADD_MEMBERSHIP` and `IP_DROP_MEMBERSHIP`. The local multi-receiver example and disabling multicast loopback on the Linux sender have been manually tested. Multicast forwarding across networks requires appropriate network infrastructure and has not been verified here.

## Socket configuration

Common settings are defined in `SocketOptions`, while `TcpSocketOptions` and `UdpSocketOptions` extend the base structure. The public `Configure()` member functions apply common settings through the protected base implementation and then apply protocol-specific settings.

| Configuration field | Socket option | Default |
| --- | --- | --- |
| `reuseAddress` | `SO_REUSEADDR` | `false` |
| `noDelay` | `TCP_NODELAY` | `false` |
| `keepAlive` | `SO_KEEPALIVE` | `false` |
| `multicastTTL` | `IP_MULTICAST_TTL` | `1` |
| `multicastLoop` | `IP_MULTICAST_LOOP` | `true` |
| `broadcast` | `SO_BROADCAST` | `false` |

The defaults above are configuration-structure defaults. Options are applied when `Configure()` is called. TTL is validated in the range 0–255 before configuration begins. The platform-specific `SetSocketOption()` wraps `setsockopt()` and reports failures through `std::system_error`.

The multicast loopback option has different semantics on Linux and Winsock: it affects sending on Linux and receiving on Winsock. Windows behavior still needs practical verification. Broadcast configuration is implemented, but a dedicated broadcast example has not yet been added.

## Build and run (Linux)

Requirements: CMake 3.15 or later, a C++20-compatible compiler, and system threading/socket support.

```bash
git clone https://github.com/kpopov128/cpp-networking.git
cd cpp-networking
cmake -S . -B build
cmake --build build -j
```

Executables are placed in `build/bin/`.

**TCP:** Start these in separate terminals from the repository root:

```bash
./build/bin/tcp_server
./build/bin/tcp_client
```

Start additional clients to exercise concurrent connections. Enter a message to receive its echo. Type `exit` in a client to disconnect; press Ctrl+C in the server terminal to exercise Linux shutdown.

**UDP unicast:**

```bash
./build/bin/udp_receiver
./build/bin/udp_sender
```

**UDP multicast:** Start `./build/bin/multicast_receiver` in several terminals, then start `./build/bin/multicast_sender` in another terminal. Enter a message and verify that each receiver prints it. Stop the unicast receiver first because the examples share UDP port 9001.

Addresses and ports are currently defined in the example source files.

## Verification and limitations

Manual Linux development checks include TCP echo communication, multiple simultaneous clients, disconnect cleanup, idle waiting, SIGINT shutdown, UDP unicast, UDP multicast with multiple local receivers and multicast loopback behavior.

- The current implementation uses blocking I/O and one worker per TCP connection; it is not yet a scalable readiness-based server.
- Windows platform abstractions exist, but full Windows build and runtime compatibility are not verified. Windows signal-based shutdown is unfinished.
- Automated tests, controlled performance benchmarks, fault injection and comprehensive lifecycle testing are not yet available.
- No TLS, authentication, database persistence or production trading functionality is implemented.

## Roadmap

- [x] TCP client/server and length-prefixed message protocol
- [x] RAII resource ownership and concurrent connection handling
- [x] Synchronized event queue and Linux shutdown path
- [x] UDP unicast and multicast examples
- [x] Common and protocol-specific socket configuration
- [ ] UDP broadcast example and packet inspection with tcpdump or Wireshark
- [ ] Non-blocking sockets and readiness-based I/O (`select`, `poll`, `epoll`)
- [ ] Alternative TCP server without a dedicated worker per client
- [ ] Automated tests and reproducible latency, throughput and resource measurements
- [ ] Explore SQL persistence and integration with PostgreSQL
- [ ] Explore Boost.Asio and TLS

A possible longer-term direction is a simulated financial exchange, including an order book, market-data distribution, connection recovery and state synchronization. These are future extensions, not existing features.
