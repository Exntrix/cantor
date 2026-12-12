# ADR-003 — Cache Policy: PAT and MTRR

**Status:** Proposed  
**Date:** 2026-12-13

## Context

Cantor OS must define a predictable memory cache policy before introducing memory-mapped devices.

Incorrect cache attributes can cause memory corruption, instability or hardware faults.

The policy must distinguish normal RAM from MMIO and framebuffer memory.

## Phase 1 Decision

Phase 1 will use the processor's existing PAT configuration without modifying it.

The kernel will:

1. Check PAT support through CPUID.
2. Read the current `IA32_PAT` MSR only if PAT is supported.
3. Record the value for diagnostics.
4. Verify the expected cache-type entries before relying on them.
5. Stop initialization if the required configuration is unavailable or unsupported.

The initial policy requires:

- PAT entry 0 to be WB (Write-Back).
- PAT entry 3 to be UC (Uncacheable).

Cantor OS will not write to `IA32_PAT` during Phase 1.

## Memory Mapping Rules

- Normal RAM uses WB when the firmware memory attributes and processor configuration permit it.
- MMIO must not be mapped through the normal RAM HHDM.
- MMIO uses a dedicated mapping with a verified UC cache policy.
- The GOP framebuffer uses a dedicated mapping, separate from the HHDM.
- Cache attributes must remain consistent across aliases of the same physical memory.
- Unsupported or ambiguous cache configurations must not be silently accepted.

## MTRR Policy

During Phase 1, MTRRs are diagnostic only.

The kernel may:

- Check MTRR support through CPUID.
- Read relevant MTRR configuration when supported.
- Record the configuration for diagnostics.

The kernel will not modify MTRRs during Phase 1.

The effective memory type must be evaluated using the processor's architectural rules for PAT and MTRRs. Cantor OS must not assume that PAT alone determines the final memory type.

## Future Work

A later phase may introduce an explicit PAT configuration.

Before that change, the implementation must:

- Verify the exact procedure against the Intel Software Developer's Manual.
- Account for active mappings and cache aliases.
- Handle TLB and cache synchronization correctly.
- Verify the resulting PAT value.
- Apply a consistent configuration to every logical processor when SMP is introduced.

## Validation Requirements

This ADR remains proposed until the policy has been checked against the relevant Intel documentation and tested in QEMU and VMware.

No PAT or MTRR modification is authorized by this ADR.
