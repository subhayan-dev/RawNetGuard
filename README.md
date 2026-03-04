<h1 align="center">RawNetGuard</h1>

<p align="center">
Low-level syscall-based networking framework for Android
</p>

<p align="center">
<img src="https://img.shields.io/badge/platform-Android-blue">
<img src="https://img.shields.io/badge/architecture-ARM64-orange">
<img src="https://img.shields.io/badge/android-7--16-green">
<img src="https://img.shields.io/badge/language-C%2B%2B-yellow">
<img src="https://img.shields.io/badge/license-MIT-brightgreen">
<img src="https://img.shields.io/badge/build-Android%20NDK-purple">
</p>

---

## Overview

**RawNetGuard** is a low-level networking framework for Android that performs network communication using **raw syscalls** instead of standard libc networking APIs.

It is designed for **security-sensitive environments** where networking APIs may be intercepted by:

- inline hooks  
- dynamic instrumentation frameworks  
- userland hooking libraries  

RawNetGuard interacts directly with the Linux kernel using **ARM64 `svc` syscalls**, reducing the attack surface.

---

## Quick Start

Minimal example:

```cpp
#include "raw_http_client.h"

int main()
{
    RawHttpClient client;

    client.connect("example.com", 443);

    std::string response = client.get("/");

    printf("%s\n", response.c_str());

    return 0;
}
```

---

## Why RawNetGuard?

Most Android networking frameworks rely on libc functions like:

- `socket`
- `connect`
- `send`
- `recv`

These functions can easily be intercepted or modified.

RawNetGuard avoids this by performing **direct kernel syscalls**, improving integrity in hostile runtime environments.

---

## Platform Support

| Platform | Supported |
|--------|--------|
| Android 7 | ✔ |
| Android 8 | ✔ |
| Android 9 | ✔ |
| Android 10 | ✔ |
| Android 11 | ✔ |
| Android 12 | ✔ |
| Android 13 | ✔ |
| Android 14 | ✔ |
| Android 15 | ✔ |
| Android 16 | ✔ |

**Architecture:** ARM64 only

---

## Core Capabilities

| Capability | Description |
|------------|-------------|
| Raw Syscalls | Direct kernel networking |
| TLS Support | HTTPS communication using OpenSSL |
| Hook Detection | Detects inline hooks |
| Caller Validation | Verifies execution context |
| DNS Resolution | Custom resolver |
| Lightweight | Minimal runtime overhead |

---

## Architecture

```
Application
     ↓
RawNetGuard
     ↓
Raw Syscalls (svc)
     ↓
Linux Kernel Networking
```

---

## Demo

Example output from RawNetGuard demonstrating:

- caller validation  
- inline hook detection  
- DNS resolution  
- HTTPS requests  

<p align="center">
<img src="docs/demo_output.png" width="500">
</p>

---

## Example Output

```
Caller Check: OK
Inline Hook Check: OK

DNS Resolve: OK

HTTPS GET Response:
HTTP/1.1 200 OK
Content-Type: application/json

HTTPS POST Response:
HTTP/1.1 200 OK
Content-Type: application/json
```

---

## Usage API

### DNS Resolution

```cpp
RawDNS dns;

std::string ip = dns.resolve("example.com");

if(ip.empty())
{
    LOGE("DNS resolution failed");
}
```

---

### HTTPS GET Request

```cpp
RawHttpClient client;

client.connect("example.com", 443);

std::string response = client.get("/");

LOGI("GET Response: %s", response.c_str());
```

---

### HTTPS POST Request

```cpp
RawHttpClient client;

client.connect("example.com", 443);

std::string payload = "{\"message\":\"hello\"}";

std::string response = client.post("/api", payload);
```

---

### Caller Integrity Check

```cpp
if(!CHECK_CALLER())
{
    CRASH_HARD();
}
```

---

### Inline Hook Detection

```cpp
if(is_inline_hooked((void*)target_function))
{
    LOGE("Hook detected");
}
```

---

## Project Structure

```
RawNetGuard/
│
├── arch/
│   └── syscall.h
│
├── core/
│   ├── memory.h
│   └── caller_check.h
│
├── anti_hook/
│   └── inline_hook.h
│
├── net/
│
├── docs/
│   └── demo_output.png
│
├── native-lib.cpp
├── CMakeLists.txt
├── README.md
└── LICENSE
```

---

## Build

Requirements:

- Android NDK
- CMake
- OpenSSL static libraries

Build with CMake:

```bash
mkdir build
cd build
cmake ..
make
```

Or build through **Android Studio** using the provided CMake configuration.

---

## Security Model

RawNetGuard reduces attack surface by:

- bypassing libc networking APIs
- executing raw syscalls
- validating caller context
- detecting inline hooks

This framework is intended for **security research and experimentation**.

---

## Limitations

- ARM64 only
- basic inline hook detection
- does not prevent kernel-level instrumentation

---

## License

MIT License

---

## Author

Subhayan Mandal

---

## Contributing

Contributions and improvements are welcome.
