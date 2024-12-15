# Senior C++20 Event Engine

High-performance concurrent event processing architecture demonstrating modern C++ design patterns.

## Features & Patterns
- **C++20 Concepts**: Type constraints and static verification (`ValidPayload`).
- **RAII & Multi-threading**: `std::jthread` with implicit cancellation (`std::stop_token`).
- **Type Erasure**: Dynamic poly-type event queue via `IEvent` interface.
- **DRY Architecture**: Generalized handler subsciption and dispatch loops.

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
./CppSeniorEngine
```
