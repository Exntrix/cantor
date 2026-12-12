# ADR-002 — Memory Protection and W^X

- **Status:** Proposed
- **Date:** 2026-12-13
- **Project:** Cantor OS
- **Phase:** 1 — Initial Kernel

## 1. Context

CantorKernel requires memory protection from its first implementation.

Executable memory must be separated from writable memory to reduce the risk of accidental code modification and memory corruption.

The policy must apply to every virtual mapping of a physical memory frame, including HHDM aliases.

## 2. Decisions

### 2.1 W^X policy

Cantor OS adopts a strict W^X policy:

A physical memory frame must never be writable through one mapping and executable through another mapping at the same time.

Memory must be either:
- Writable and non-executable (RW/NX).
- Read-only and executable (RX).
- Read-only and non-executable (R/NX).

Writable and executable mappings (RWX) are forbidden.

### 2.2 Kernel image permissions

The kernel image is divided into three logical regions:

| Region | Permissions |
|---|---|
| Code | Read + Execute |
| Read-only data | Read + NX |
| Writable data and BSS | Read + Write + NX |

The linker layout and page-table permissions must agree.

No loadable kernel segment may require simultaneous write and execute permissions.

### 2.3 HHDM aliases

HHDM mappings must preserve the W^X policy.

In particular:
- Kernel code aliases are read-only and NX.
- Read-only data aliases are read-only and NX.
- Writable kernel data aliases are RW and NX.
- No HHDM alias may make executable kernel memory writable.

The policy applies across all aliases of the same physical frame.

### 2.4 Kernel stack

The kernel stack is writable and non-executable.

A guard page should be placed next to the stack where the initial memory layout permits it.

### 2.5 NX support

CantorKernel must verify processor support for the NX page-table feature before using NX page-table entries.

If the required NX support is unavailable, Phase 1 must stop with a diagnostic rather than silently continue without the protection policy.

### 2.6 Page-table memory

Page tables must remain writable when the kernel needs to modify them.

Their mappings must remain non-executable.

### 2.7 Temporary identity mappings

Temporary identity mappings are permitted only where required for the boot transition.

They must follow the same W^X rules.

They must be removed when no longer needed, followed by the required translation invalidation.

## 3. Consequences

### Positive

- Reduces the risk of executing writable memory.
- Prevents writable aliases of executable kernel code.
- Establishes a consistent protection policy from the beginning.
- Provides a foundation for future user-space isolation.

### Trade-offs

- Page-table management becomes more complex.
- Linker sections and page permissions must remain synchronized.
- Memory aliases require careful tracking.
- Some transition code requires special mapping treatment.

## 4. Validation

Validation requires:
- Checking kernel segment permissions.
- Checking HHDM aliases.
- Checking that no physical frame is simultaneously writable and executable through different mappings.
- Verifying NX support before enabling NX mappings.
- Testing page permissions under QEMU with OVMF.

**B1 remains unvalidated until the complete boot transition has been tested.**
