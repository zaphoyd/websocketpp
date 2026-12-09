WebSocket++ (0.8.2)
==========================

WebSocket++ is a header only C++ library that implements RFC6455 The WebSocket
Protocol. It allows integrating WebSocket client and server functionality into
C++ programs. It uses interchangeable network transport modules including one
based on raw char buffers, one based on C++ iostreams, and one based on Asio 
(either via Boost or standalone). End users can write additional transport
policies to support other networking or event libraries as needed.

Major Features
==============
* Full support for RFC6455
* Partial support for Hixie 76 / Hybi 00, 07-17 draft specs (server only)
* Message/event based interface
* Supports secure WebSockets (TLS), IPv6, and explicit proxies.
* Flexible dependency management (C++11 Standard Library or Boost)
* Interchangeable network transport modules (raw, iostream, Asio, or custom)
* Portable/cross platform (Posix/Windows, 32/64bit, Intel/ARM/PPC)
* Thread-safe

Building with Boost 1.88.0
=========================

The CMake examples and tests require Boost 1.88.0 or newer, with the `thread`,
`random` (examples), and `unit_test_framework` (tests) components built. Boost.Asio
requires C++11 or newer. Boost.System is header-only and does not need linking.

```sh
cmake -S . -B build -DBOOST_ROOT=/path/to/boost_1_88_0 \
    -DBUILD_EXAMPLES=ON -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

For a staged Boost source build, set `Boost_DIR` to
`/path/to/boost_1_88_0/stage/lib/cmake/Boost-1.88.0` if CMake cannot find it.
WebSocket++'s `get_io_service()` and `init_asio()` APIs remain available; with
modern Boost they use `boost::asio::io_context`.

Get Involved
============

[![Build Status](https://travis-ci.org/zaphoyd/websocketpp.png)](https://travis-ci.org/zaphoyd/websocketpp)

**Project Website**
http://www.zaphoyd.com/websocketpp/

**User Manual**
http://docs.websocketpp.org/

**GitHub Repository**
https://github.com/zaphoyd/websocketpp/

GitHub pull requests should be submitted to the `develop` branch.

**Announcements Mailing List**
http://groups.google.com/group/websocketpp-announcements/

**IRC Channel**
 #websocketpp (freenode)

**Discussion / Development / Support Mailing List / Forum**
http://groups.google.com/group/websocketpp/

Author
======
Peter Thorson - websocketpp@zaphoyd.com
