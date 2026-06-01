# Car Inventory Database (Hash Table)

A C++ implementation of a car dealership inventory management system using an
open-addressing hash table. Built for CMSC 341 (Data Structures) at UMBC.

## What it does

Stores and manages vehicle inventory records with fast insertion, deletion,
lookup, and updates. Handles hash collisions through Quadratic Probing and
Double Hashing, and implements incremental rehashing to avoid expensive
full-table rebuilds during resizing.

Each vehicle record contains:
- Vehicle model
- Dealer ID
- Inventory quantity

Records are uniquely identified by `(Model, Dealer ID)`.

## Features

- Insert, lookup, update, and remove vehicle records
- Collision resolution via Quadratic Probing and Double Hashing
- Dynamic table resizing based on load factor
- Incremental rehashing — migrates ~25% of records per operation
- Lazy deletion of removed records
- Custom hash functions

## Collision Resolution

**Quadratic Probing**
Uses `index + i²` to find the next available slot, reducing primary clustering.

**Double Hashing**
Uses a second hash function to determine step size: `index + i * stepSize`
Reduces secondary clustering and improves key distribution.

## Incremental Rehashing

The most notable feature of this implementation. Instead of rebuilding the
entire table at once when resizing:

1. A larger table is created alongside the existing one
2. Roughly 25% of records are migrated per future operation
3. The old table is deleted once migration completes

This prevents large performance spikes and mirrors strategies used in
production database and cache systems.

## Project Structure

| File | Description |
|---|---|
| `dealer.h` | Class interface and declarations |
| `dealer.cpp` | Hash table implementation |
| `driver.cpp` | Instructor-provided demonstration program |
| `mytest.cpp` | Student-written test suite |

## Test Coverage (mytest.cpp)

- Insertion and retrieval correctness
- Collision resolution behavior
- Load factor management
- Incremental rehashing correctness
- Lazy deletion
- Dynamic resizing
- Edge cases (empty table, full table, duplicate keys)

## How to Build and Run

```bash
# Build
make

# Run tests
make run

# Check for memory leaks
make val
```

## Technical Concepts

- Hash Tables
- Open Addressing
- Quadratic Probing
- Double Hashing
- Incremental Rehashing
- Dynamic Resizing
- Load Factor Management
- Lazy Deletion
- Collision Resolution
- Custom Hash Functions

## Course

CMSC 341 — Data Structures, University of Maryland Baltimore County (UMBC)