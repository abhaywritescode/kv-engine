# KV Engine

A lightweight, high-throughput, Redis-compatible in-memory key-value storage engine written in ISO C++14.

![C++14](https://img.shields.io/badge/C%2B%2B-14-blue.svg)
![Protocol](https://img.shields.io/badge/Protocol-RESP%202.0-orange.svg)
![Build](https://img.shields.io/badge/IDE-Visual%20Studio%202022-purple.svg)

---

## Overview

KV Engine is designed for low-latency, concurrent key-value operations over TCP using the **RESP 2.0** (REdis Serialization Protocol). It combines an asynchronous network layer with a dedicated worker thread pool and periodic binary snapshotting to balance throughput with basic durability.

## Key Features

- **Hybrid Concurrency Model:** Asynchronous TCP I/O loop powered by `Boost.Asio` paired with a worker thread pool executor to offload command processing and minimize request latency.
- **RESP 2.0 Support:** Implements a custom RESP 2.0 parser and response serializer, enabling compatibility with standard Redis clients.
- **Thread-Safe In-Memory Store:** Custom hash map protected by mutex guards to prevent data races under concurrent read/write workloads.
- **Snapshot Persistence:** A detached background thread periodically serializes the store into a binary snapshot file and automatically reloads persisted state on server startup.

## Architecture

1. **Network Layer (`Boost.Asio`):** Accepts incoming client connections asynchronously and manages socket read/write operations on the main I/O context.
2. **Protocol Layer (RESP 2.0):** Parses raw TCP byte streams into structured commands and formats responses back into RESP wire format.
3. **Execution Layer (Thread Pool):** Dispatches parsed commands across worker threads for concurrent execution.
4. **Storage & Persistence:** Worker threads interact with a mutex-guarded hash map, while an independent background thread handles periodic binary serialization to disk.

## Supported Commands

| Command | Syntax | Description |
| :--- | :--- | :--- |
| `PING` | `PING` | Tests server connectivity. |
| `SET` | `SET key value` | Inserts or updates a key-value pair. |
| `GET` | `GET key` | Retrieves the value associated with a key. |
| `DEL` | `DEL key` | Removes a key and its value from the store. |

## Tech Stack & Prerequisites

- **Language:** ISO C++14
- **IDE / Compiler:** Visual Studio 2022 (MSVC)
- **Package Manager:** [vcpkg](https://github.com/microsoft/vcpkg)
- **Dependency:** `Boost.Asio`

## Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/abhaywritescode/kv-engine.git
cd kv-engine
```

### 2. Install Dependencies via vcpkg

```bash
vcpkg integrate install
```

### 3. Build & Run

1. Open the `.sln` solution file in **Visual Studio 2022**.
2. Verify **Use Vcpkg Manifest** is set to **Yes** under **Project Properties → Configuration Properties → vcpkg**.
3. Verify the C++ Language Standard is set to **ISO C++14 Standard (`/std:c++14`)** under **C/C++ → Language**.
4. Select your target configuration (`Debug` or `Release`) and platform (`x64`).
5. Build and run the project (`Ctrl + F5`) — vcpkg will automatically resolve and install `boost-asio` from `vcpkg.json` during the build.

### 4. Testing with Python

Install the official Redis Python client:

```bash
pip install redis[hiredis]
```

Run the following script while the server is active on port `6379`:

```python
import redis

# connect to the server
r = redis.Redis(
    host='127.0.0.1',
    port=6379,
    decode_responses=True,
    protocol=2,
    driver_info=None,
)

# set command
r.set('mykey', 'hello')

# get command
val = r.get('mykey')
print(val) # hello

# delete command
r.delete('mykey')
val = r.get('mykey')
print(val) # None
```

## Roadmap

- [ ] **TTL (Time-To-Live):** Key expiration support with active/lazy eviction *(In Progress)*
- [ ] **RESP 2.0 Parser Hardening:** Improved handling for fragmented TCP frames, pipelining, and malformed input edge cases
- [ ] **Authentication:** Client authentication support (`AUTH`)
- [ ] **TLS / SSL Encryption:** Encrypted client-server communication using OpenSSL

## License

This project is open source. See the [LICENSE.txt](LICENSE.txt) file for details.
