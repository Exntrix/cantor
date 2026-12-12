# x86_64 Architecture

This directory contains architecture-specific code for CantorKernel.

## Responsibilities

- CPU initialization
- Global Descriptor Table (GDT)
- Interrupt Descriptor Table (IDT)
- CPU register management
- Architecture-specific assembly routines

## Planned Files

| File | Purpose |
|---|---|
| `entry.S` | Kernel entry point |
| `gdt.c` | GDT initialization |
| `idt.c` | IDT initialization |
| `cpu.h` | CPU-related definitions |

## Target

- Architecture: x86_64
- Boot mode: UEFI through Limine
- Languages: C and Assembly

## Development Status

**Status:** Not started.
