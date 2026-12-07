# KeyLite

KeyLite is a lightweight, Redis-inspired in-memory key-value store built from scratch in C.

> 🚧 **Currently Under Development**

KeyLite is a personal project focused on understanding how in-memory key-value databases work internally by implementing the core components from scratch.

## Current Features

- `SET key value` — Store a key-value pair
- `GET key` — Retrieve a value using its key
- `DEL key` — Delete a key-value pair
- `EXISTS key` — Check whether a key exists
- `KEYS` — Display all stored keys
- `COUNT` — Display the number of stored keys
- `FLUSHALL` — Remove all stored data
- `HELP` — Display available commands
- `EXIT` — Exit KeyLite

## Current Implementation

- [x] Interactive command-line interface
- [x] Custom hash table
- [x] Hash-based key lookup
- [x] Collision handling using separate chaining
- [x] Dynamic memory allocation
- [x] Linked-list based bucket entries
- [x] Key deletion
- [x] Memory cleanup

## Example

```text
keylite> SET name Lakshya
OK

keylite> GET name
Lakshya

keylite> SET language C
OK

keylite> COUNT
2

keylite> EXISTS name
1

keylite> DEL name
1

keylite> GET name
(nil)
```

## Roadmap

- [ ] Dynamic hash table resizing
- [ ] Data persistence (`SAVE` / `LOAD`)
- [ ] Key expiration (TTL)
- [ ] Automated tests
- [ ] TCP server interface
- [ ] Multiple client support

## Build and Run

Compile KeyLite using:

```bash
make
```

Run:

```bash
./keylite
```

Or compile and run using:

```bash
make run
```

Clean the compiled executable:

```bash
make clean
```

## Project Structure

```text
KeyLite/
├── src/
│   ├── main.c
│   ├── database.c
│   └── database.h
├── tests/
├── Makefile
├── README.md
└── .gitignore
```

## Tech

- C
- Clang
- Make
- Git

## Project Status

🚧 KeyLite is actively under development. More database features, persistence, testing, and networking capabilities will be added in future versions.