# ADR-001: Memory Map, HHDM and Boot Handoff

- **Status:** Proposed
- **Date:** 2026-12-13
- **Phase:** 1 — Initial Kernel
- **Applies to:** CantorKernel
- **Decision scope:** Memory map handling, higher-half mapping and boot information

## 1. Context

CantorKernel needs a clearly defined memory model before implementing physical memory management, virtual memory management and memory allocation.

The kernel must be able to:

- Identify usable physical memory.
- Preserve reserved memory regions.
- Access physical memory through a defined virtual mapping.
- Avoid unsafe mappings of MMIO and framebuffer regions.
- Maintain a clear separation between bootloader responsibilities and kernel responsibilities.

The initial kernel uses the **Limine bootloader and its official boot protocol**.

A future custom bootloader named CantorBoot may be developed. However, it is not part of the initial boot implementation.

## 2. Decisions

### 2.1 Higher-half kernel

CantorKernel will use a higher-half virtual address layout.

Kernel virtual addresses and physical addresses must be treated as separate address spaces.

The kernel must never assume that a virtual address is directly usable as a physical address.

The exact virtual address layout will be documented and implemented progressively as the memory management subsystem develops.

The initial mappings depend on the boot protocol and the executable configuration provided to Limine.

### 2.2 Higher Half Direct Map (HHDM)

The kernel may use a Higher Half Direct Map to access eligible physical memory through a predictable virtual address offset.

The HHDM offset must be obtained from the boot protocol when the corresponding Limine request is implemented.

The kernel must not assume that every physical address is mapped through the HHDM.

Only eligible memory regions should be mapped.

In particular:

- Physical memory holes must remain unmapped.
- Reserved regions must not automatically be treated as usable RAM.
- MMIO regions require dedicated mapping decisions.
- Framebuffer memory requires its own mapping and cache policy.
- Memory mappings must not create conflicting virtual aliases with incompatible cache attributes.

The HHDM implementation must preserve the physical memory layout rather than assuming that physical memory is one continuous usable region.

### 2.3 Memory map normalization

The kernel will eventually maintain an internal memory map independent of the bootloader's specific memory type definitions.

The normalized memory categories will include:

- Usable memory
- Bootloader-reclaimable memory
- Kernel and boot allocations
- ACPI reclaimable memory
- ACPI NVS memory
- Reserved memory
- Firmware runtime memory
- MMIO regions
- Framebuffer memory
- Persistent or unaccepted memory, when applicable

The kernel must preserve the original bootloader memory type alongside its internal classification when that information is available and relevant.

This prevents loss of information needed by future subsystems.

Memory regions must not be considered usable until their ownership and reclamation conditions have been verified.

### 2.4 Memory ownership

Memory ownership must be explicit.

The kernel must distinguish between:

- Memory currently owned by the kernel.
- Memory reserved by the bootloader.
- Memory that can be reclaimed after the bootloader's requirements have ended.
- Memory that must remain reserved for firmware or hardware.

Bootloader-reclaimable memory must not be reused before the kernel has confirmed that it is safe to do so.

The physical memory allocator will be responsible for managing usable regions once implemented.

### 2.5 MMIO and framebuffer mappings

MMIO and framebuffer regions must not be treated as ordinary usable RAM.

They require dedicated virtual mappings with suitable permissions and cache attributes.

The kernel must avoid creating multiple aliases of the same physical region with conflicting cache policies.

The cache policy must remain consistent with the boot protocol and the decisions documented in ADR-003.

### 2.6 Boot handoff and protocol independence

For the initial implementation, CantorKernel will consume boot information through the official Limine boot protocol.

The kernel must follow the exact structures, requests and requirements documented by the selected Limine protocol revision.

The kernel must not invent or assume undocumented bootloader fields.

A future version of CantorBoot may introduce a standardized internal handoff structure named `CantorBootInfo`.

This structure is a future architectural decision and is **not required or consumed by CantorKernel 0.0.1**.

If CantorBoot replaces Limine in the future, the handoff interface will be reviewed and documented in a separate decision.

### 2.7 UEFI responsibilities

When booting through UEFI, the bootloader is responsible for completing its UEFI boot process and leaving the kernel in the execution environment defined by the boot protocol.

With Limine, CantorKernel must follow the state provided by Limine.

The kernel must not attempt to use UEFI Boot Services after control has been transferred to it.

Any future custom bootloader must define and implement its own UEFI transition and memory-map handling requirements.

## 3. Consequences

### Positive consequences

- The kernel has a clear separation between physical and virtual addresses.
- Memory management remains independent of the bootloader's internal implementation.
- Reserved memory is less likely to be accidentally reused.
- MMIO and framebuffer mappings receive dedicated treatment.
- A future custom bootloader can be introduced without requiring the kernel's entire memory architecture to be redesigned.

### Negative consequences

- The memory management subsystem will require careful implementation.
- Memory-map normalization introduces an additional abstraction layer.
- HHDM mappings require careful handling of physical memory holes and cache attributes.
- Supporting multiple bootloaders in the future will require additional validation.

## 4. Implementation scope

This ADR defines architectural decisions. It does not mean that all described features are already implemented.

For CantorKernel 0.0.1:

- Limine is the bootloader.
- The kernel uses the official Limine boot protocol.
- No complete physical memory allocator is required.
- No complete virtual memory manager is required.
- No custom CantorBoot implementation is required.
- No `CantorBootInfo` structure is required for the initial boot milestone.

Memory-map parsing and HHDM support will be introduced when the corresponding kernel milestones begin.

## 5. Validation

The decisions in this ADR must be validated progressively.

Validation will include:

- Confirming that the kernel receives the expected boot information from Limine.
- Checking that memory-map entries are interpreted correctly.
- Verifying that reserved regions are not treated as usable RAM.
- Verifying that HHDM mappings cover only eligible physical regions.
- Checking that MMIO and framebuffer mappings use appropriate cache attributes.
- Ensuring that memory ownership is preserved during reclamation.

Features that have not yet been implemented and tested must remain marked as unvalidated.

## 6. Future review

This ADR must be reviewed when:

- The physical memory manager is implemented.
- The virtual memory manager is implemented.
- HHDM mappings are introduced.
- A custom CantorBoot bootloader is considered.
- The boot handoff interface changes.
- New memory types or hardware requirements are introduced.
