# ADR-003: Cache Policy — PAT and MTRR

- **Status:** Proposed
- **Date:** 2026-12-13
- **Project:** Cantor OS
- **Phase:** 1 — Initial Kernel

## 1. Context

Cantor OS must define a predictable memory cache policy before introducing memory-mapped devices and advanced memory management.

Incorrect cache attributes can cause memory corruption, instability or hardware faults.

The policy must distinguish between:

- Normal RAM
- Memory-mapped I/O (MMIO)
- Framebuffer memory
- Other reserved physical memory regions

The initial kernel uses the Limine boot protocol. Its documented x86-64 memory caching configuration is therefore the starting point for CantorKernel.

## 2. Phase 1 Decisions

### 2.1 PAT configuration

CantorKernel will use the PAT configuration provided by the boot environment.

The kernel will not modify the IA32_PAT MSR during Phase 1.

When the processor supports PAT, the Limine protocol specifies the following layout:

| PAT entry | Memory type |
|---|---|
| PAT0 | WB (Write-Back) |
| PAT1 | WT (Write-Through) |
| PAT2 | UC- (Uncacheable Minus) |
| PAT3 | UC (Uncacheable) |
| PAT4 | WP (Write-Protected) |
| PAT5 | WC (Write-Combining) |
| PAT6 | Unspecified |
| PAT7 | Unspecified |

CantorKernel must:

1. Check PAT support through CPUID before accessing IA32_PAT.
2. Read IA32_PAT only when PAT is supported.
3. Record the value for diagnostics.
4. Verify the entries required by the mappings it intends to use.
5. Avoid relying on unspecified PAT entries.

If the observed configuration does not match the boot protocol requirements, the kernel must not silently assume that the expected cache types are available.

The affected memory-mapping functionality must remain disabled until a valid configuration is established.

The minimal serial-output milestone must not depend on PAT.

### 2.2 Normal RAM

Normal RAM should use WB caching when permitted by the boot protocol and processor configuration.

The initial kernel must respect the memory attributes established by Limine.

The kernel must not introduce conflicting cache attributes for aliases of the same physical memory.

### 2.3 MMIO

MMIO regions must not be treated as ordinary RAM.

They require dedicated mappings with an appropriate cache policy.

UC caching must be used where required by the hardware and supported by the verified processor configuration.

The kernel must not assume that PAT alone determines the effective memory type.

The effective type must account for the applicable PAT, MTRR and architectural rules.

### 2.4 Framebuffer

The framebuffer provided by Limine must be treated separately from ordinary RAM.

The Limine protocol specifies WC caching through PAT5 when PAT is supported.

CantorKernel must respect the cache policy established for the framebuffer and avoid creating conflicting aliases.

The framebuffer must not be mapped through another virtual address with an incompatible cache policy.

Framebuffer support is not required for CantorKernel 0.0.1, which initially uses serial output.

## 3. MTRR Policy

During Phase 1, MTRRs are diagnostic only.

The kernel may:

- Check MTRR support through CPUID.
- Read MTRR configuration when supported.
- Record relevant configuration values for diagnostics.
- Evaluate the effective memory type when memory mapping support is implemented.

The kernel will not modify MTRRs during Phase 1.

The Limine protocol leaves MTRRs configured as established by the firmware.

CantorKernel must not assume that PAT alone determines the final memory type.

Any future MTRR modification requires a separate architectural decision and validation against the processor documentation.

## 4. Cache Alias Rules

The same physical memory region must not be mapped through multiple virtual addresses with incompatible cache attributes.

In particular:

- WB and WC aliases must not be introduced for the same physical memory.
- MMIO mappings must not inherit normal RAM cache assumptions.
- Framebuffer mappings must preserve their intended cache policy.
- Cache attributes must be considered alongside page permissions and memory ownership.

The memory manager must track cache attributes when creating and modifying mappings.

## 5. Future PAT Configuration

A later phase may introduce an explicit PAT configuration.

Before any modification, the implementation must:

- Verify the exact procedure against the Intel Software Developer's Manual.
- Verify processor support.
- Account for active mappings and cache aliases.
- Perform the required cache and TLB synchronization.
- Verify the resulting PAT value.
- Apply a consistent configuration to every logical processor when SMP is introduced.

No PAT reconfiguration is authorized by this ADR.

## 6. Implementation Scope

This ADR defines architectural decisions. It does not mean that cache-management functionality is already implemented.

For CantorKernel 0.0.1:

- No PAT modification is performed.
- No MTRR modification is performed.
- No complete MMIO mapping subsystem is required.
- No framebuffer mapping subsystem is required.
- No advanced cache-management subsystem is required.
- Serial output remains the initial debugging interface.

PAT and MTRR diagnostics may be implemented when processor feature detection is introduced.

## 7. Validation Requirements

Validation will be performed progressively.

It must eventually include:

- Checking PAT support through CPUID.
- Verifying the PAT configuration against the selected Limine protocol.
- Checking the relevant MTRR configuration.
- Evaluating effective memory types.
- Checking cache attributes across physical memory aliases.
- Verifying MMIO mapping policies.
- Verifying framebuffer mapping policies.
- Testing under QEMU with OVMF and VMware.

No cache configuration is considered validated until it has been checked against the relevant processor documentation and tested.

## 8. Future Review

This ADR must be reviewed when:

- The virtual memory manager is implemented.
- MMIO mappings are introduced.
- Framebuffer support is introduced.
- PAT reconfiguration is considered.
- MTRR management is considered.
- SMP support is introduced.
- The bootloader or boot protocol changes.
