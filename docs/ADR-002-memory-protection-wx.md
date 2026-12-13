# ADR-002: Memory Protection and W^X

- **Status:** Proposed
- **Date:** 2026-12-13
- **Project:** Cantor OS
- **Phase:** 1 — Initial Kernel

## 1. Context

CantorKernel requires a consistent memory protection policy as its virtual memory management subsystem develops.

Executable memory must be separated from writable memory to reduce the risk of accidental code modification and memory corruption.

The policy must account for every virtual mapping managed by the kernel, including aliases that refer to the same physical memory frame.

The initial CantorKernel 0.0.1 milestone does not yet implement a complete page-table manager. Therefore, this ADR defines the target architecture and the requirements for its progressive implementation.

## 2. Decisions

### 2.1 W^X policy

Cantor OS adopts a strict W^X (Write XOR Execute) policy.

A physical memory frame must not be writable through one kernel-managed mapping and executable through another kernel-managed mapping at the same time.

The permitted mapping permissions are:

- Read + Write + NX (RW/NX).
- Read + Execute (RX).
- Read-only + NX (R/NX).

Writable and executable mappings (RWX) are forbidden.

The policy applies across all virtual aliases managed by the kernel, not only individual virtual addresses.

Exceptions must not be introduced without a documented architectural decision.

### 2.2 Kernel image permissions

The kernel image is divided into three logical regions:

| Region | Permissions |
|---|---|
| Code | Read + Execute |
| Read-only data | Read-only + NX |
| Writable data and BSS | Read + Write + NX |

The linker layout and page-table permissions must agree.

No loadable kernel segment may require simultaneous write and execute permissions.

Section boundaries must be aligned appropriately to page boundaries when necessary to prevent sections with different permissions from sharing a page.

The final permissions must be applied at page granularity.

### 2.3 HHDM aliases

HHDM mappings must preserve the W^X policy.

In particular:

- Kernel code must not become writable through an HHDM alias.
- Read-only kernel data must not become writable through an HHDM alias.
- Writable kernel data must remain non-executable.
- No alias may introduce a writable mapping of a physical frame that is executable through another kernel-managed mapping.

HHDM permissions must be selected according to the physical region and its intended use.

The kernel must not assume that every physical frame has identical permissions.

### 2.4 Kernel stack

The kernel stack must be writable and non-executable.

A guard page should be introduced when the kernel manages its own virtual memory layout and can safely reserve an unmapped page next to the stack.

The initial stack supplied by Limine remains governed by the boot protocol until the kernel establishes its own stack mapping.

Guard pages are a later memory-management milestone and are not required for the initial serial-output milestone.

### 2.5 NX support

CantorKernel must verify processor support for the NX page-table feature before relying on NX permissions.

The kernel must not enable unsupported processor features or write unsupported control-register bits.

If NX is unavailable, the kernel must not claim that the W^X protection policy is fully enforced.

A kernel configuration that requires strict W^X enforcement must stop with a diagnostic when the required NX support is unavailable.

The exact initialization sequence must be defined when processor feature detection and page-table management are implemented.

### 2.6 Page-table memory

Page-table memory must remain writable by the kernel when page-table modifications are required.

Its virtual mappings must remain non-executable.

The kernel must distinguish between the permissions of page-table memory and the permissions described by the entries stored inside those tables.

Page-table pages must not be exposed as executable memory.

### 2.7 Temporary identity mappings

Identity mappings may be used when required by a documented boot or memory-management transition.

They must follow the same W^X rules as other kernel-managed mappings.

If an identity mapping is no longer required, it should be removed.

Any page-table modification must be followed by the appropriate translation invalidation procedure.

CantorKernel must not assume that it owns or can immediately remove mappings established by Limine.

Inherited mappings must be handled according to the selected boot protocol and the kernel's page-table ownership model.

### 2.8 Bootloader-provided mappings

The initial memory mappings are established according to the Limine boot protocol.

CantorKernel must not assume that it controls every mapping immediately after entry.

When the kernel eventually establishes or takes ownership of its own page tables, it must verify that the resulting mappings satisfy the W^X policy.

The transition must avoid introducing writable and executable aliases of the same physical frame.

## 3. Consequences

### Positive consequences

- Reduces the risk of executing writable memory.
- Prevents incompatible writable and executable aliases.
- Establishes a consistent protection policy for future memory-management components.
- Provides a foundation for future user-space isolation.
- Encourages clear separation between code, read-only data and writable data.

### Trade-offs

- Page-table management becomes more complex.
- Linker sections and page permissions must remain synchronized.
- Memory aliases require careful tracking.
- NX support must be detected and handled explicitly.
- Initial boot mappings may require a controlled transition before the kernel can fully enforce its own policy.

## 4. Implementation scope

This ADR defines architectural decisions. It does not mean that all described protections are already implemented.

For CantorKernel 0.0.1:

- The kernel uses the initial execution environment provided by Limine.
- A complete page-table manager is not required.
- A physical memory allocator is not required.
- A custom kernel stack is not required.
- Guard pages are not required.
- Full W^X enforcement is not claimed until the kernel controls and validates its mappings.

The W^X policy will be progressively enforced when the virtual memory management subsystem is implemented.

## 5. Validation

Validation will be performed as the relevant subsystems become available.

It must eventually include:

- Checking kernel ELF segment permissions.
- Checking linker section alignment.
- Checking page-table permissions.
- Checking HHDM aliases.
- Verifying that no physical frame has simultaneous writable and executable kernel-managed mappings.
- Verifying NX support before relying on NX permissions.
- Testing page permissions under QEMU with OVMF.
- Verifying that changes to page tables are followed by the required translation invalidation.

Features that have not been implemented and tested must remain marked as unvalidated.

## 6. Future review

This ADR must be reviewed when:

- The kernel establishes its own page tables.
- The physical memory manager is implemented.
- The virtual memory manager is implemented.
- HHDM mappings are introduced.
- The kernel switches to its own stack.
- User-space memory isolation is introduced.
- New executable memory requirements are identified.
