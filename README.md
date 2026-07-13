# SplayNet

A splay-tree based simulation of a self-adjusting network with lazy
resynchronization: nodes communicate over a `physical` splay tree
(representing the actual network topology), while a `logical` splay tree
tracks access patterns and adjusts itself (via splaying) on every
communication. Once the accumulated routing cost since the last sync
crosses a threshold `alpha`, the physical tree is rebuilt to match the
logical one (`LazySplayNet::sync`).

## Layout

```
SplayTree/          Core splay tree
Lazy/                LazySplayNet: logical/physical tree pair with lazy resync
tests/                GoogleTest suite
```

## Building

Requires CMake >= 3.14, a C++17 compiler, and GoogleTest development

```bash
mkdir build && cd build
cmake ..
make -j
```

## Running the tests

```bash
cd build
./splaynet_tests
```

## TODO
add articles