# Memory Management

This directory contains the memory management subsystem of CantorKernel.

## Responsibilities

- Physical memory management (PMM)
- Virtual memory management (VMM)
- Page table management
- Memory allocation
- Memory protection

## Planned Components

| Component | Purpose |
|---|---|
| PMM | Physical memory allocation |
| VMM | Virtual memory mapping |
| Paging | Page table management |

## Architecture

- Target: x86_64
- Memory model: higher-half kernel
- HHDM: RAM direct mapping
- Protection: W^X

## Development Status

**Status:** Not started.

Implementation will follow the memory architecture decisions documented in `docs/adr/`.
