# rusty-bazel — Mini Embedded Process Health Monitor

This project implements a small process health monitor intended for embedded Linux (Yocto) environments.
It monitors configured processes and restarts them via configured commands when they are not running.

## Features
- Monitor processes by name (via `/proc/*/comm`)
- Restart via an arbitrary command (supports `systemctl restart <unit>` for systemd)
- Written in C++ with a testable `Monitor` class
- Built with Bazel
- Includes unit tests using GoogleTest
- systemd unit and Yocto recipe (starter)

## Quickstart (development)
1. Build:
```bash
bazel build //services/process_monitor:process_monitor