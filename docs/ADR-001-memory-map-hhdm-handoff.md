# ADR-001 — Memory Map, HHDM and Boot Handoff

- **Status:** Proposed
- **Date:** 2026-12-13
- **Project:** Cantor OS
- **Phase:** 1 — Initial Kernel

## 1. Context

Cantor OS requires a predictable memory layout when transferring control from the bootloader to CantorKernel.

The kernel must receive a normalized description of physical memory and a defined method for accessing physical RAM through a Higher Half Direct Map (HHDM).

The memory architecture must avoid accidental overlaps, preserve boot-time allocations and provide a clear separation between RAM, MMIO and framebuffer mappings.

## 2. Decisions

### 2.1 Higher-half kernel

CantorKernel will use a higher-half virtual address space.

The kernel image will be linked for a high virtual address. Its physical load address will be handled separately by the bootloader.

The initial transition may use temporary identity mappings. These mappings are not intended to remain permanently.

### 2.2 HHDM

The HHDM provides a direct virtual mapping of eligible physical RAM.

The HHDM:
- Uses a fixed offset communicated through the boot handoff.
- Maps eligible RAM regions.
- Uses non-executable mappings.
- Does not map MMIO or framebuffer regions.
- Leaves physical memory holes unmapped.

Large pages may be used for compatible regions. Special boundaries and regions requiring different permissions use smaller pages.

### 2.3 Memory classification

CantorBoot must normalize the firmware memory map into Cantor-defined memory classes.

Initial classes include:

- Usable RAM
- Loader and boot-services memory
- Boot allocations
- ACPI reclaimable memory
- ACPI NVS memory
- Reserved memory
- Runtime memory
- MMIO
- Framebuffer
- Persistent or unaccepted memory

Raw firmware memory types must not become the kernel's permanent memory-management interface.

### 2.4 Memory ownership

The kernel must not allocate memory that is still reserved for boot structures or other protected purposes.

Loader memory and boot allocations remain reserved until the kernel explicitly releases them.

The physical memory manager will only manage regions classified as usable.

### 2.5 MMIO and framebuffer

MMIO and framebuffer mappings must use dedicated virtual mapping regions.

They must not be included in the ordinary RAM HHDM.

Their cache policy must be selected according to the verified platform memory attributes and Cantor's cache policy.

### 2.6 Boot handoff

The bootloader and kernel share a versioned handoff structure.

It must contain at least:

- Signature
- Structure version
- Structure size
- HHDM offset
- Kernel physical and virtual addresses
- Kernel image size and entry point
- Normalized memory map
- Reserved boot ranges
- Kernel stack information
- ACPI RSDP address, when available
- Framebuffer information, when available

The handoff ABI is defined in a shared header.

Pointers must have explicitly defined address semantics. The kernel must never guess whether a pointer is physical or virtual.

### 2.7 UEFI memory map

The bootloader must use the firmware-provided descriptor size when parsing the UEFI memory map.

All allocations required for the handoff and transition must be prepared before the final memory-map retrieval and ExitBootServices operation.

After successful ExitBootServices, no UEFI Boot Services may be called.

## 3. Consequences

### Positive

- Predictable memory layout.
- Clear separation between physical and virtual memory.
- Reduced risk of memory ownership conflicts.
- Stable interface between CantorBoot and CantorKernel.
- Dedicated treatment of MMIO and framebuffer.

### Trade-offs

- Higher-half initialization increases early boot complexity.
- Memory-map normalization requires careful implementation.
- Temporary identity mappings add transition complexity.
- The handoff ABI must remain compatible between bootloader and kernel versions.

## 4. Validation

This ADR is a design decision, not proof of a working implementation.

Validation requires:
- Correct memory-map parsing.
- Correct HHDM mappings.
- Correct physical-to-virtual address handling.
- Successful transfer to the kernel.
- Tests under QEMU with OVMF.

**B1 remains unvalidated until CantorBoot's UEFI transition has been tested.**
