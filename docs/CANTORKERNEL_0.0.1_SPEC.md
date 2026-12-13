
# CantorKernel 0.0.1 — Technical Specification

**Project:** Cantor OS  
**Component:** CantorKernel  
**Version:** 0.0.1  
**Architecture:** x86_64  
**Languages:** C and Assembly  
**Firmware:** UEFI  
**Bootloader:** Limine v12.11.3  
**Status:** Technical draft — not yet tested

---

## 1. Purpose

CantorKernel is the independent kernel of Cantor OS.

The objective of version 0.0.1 is to achieve the first successful kernel boot.

This version must be able to:

- Boot in a UEFI virtual machine.
- Be loaded by Limine.
- Execute the Assembly entry point.
- Transfer execution correctly to C code.
- Initialize COM1 serial output.
- Verify the Base Revision contract.
- Display `Welcome to Cantor OS`.
- Remain operational after displaying the message.

This version is not yet a fully usable operating system.

## 2. Scope

### 2.1 Included

- Minimal kernel initialization.
- x86_64 entry point.
- Assembly-to-C handoff.
- Base Revision Tag verification.
- COM1 serial output.
- Controlled halt loop.

### 2.2 Excluded

The following features are outside the scope of version 0.0.1:

- Full memory manager.
- Dynamic memory allocation.
- Interrupt management.
- Process and thread management.
- Filesystem.
- General hardware drivers.
- Networking.
- Graphical interface.
- Interactive shell.
- User management.
- Application management.

These features will be studied and implemented in later versions.

## 3. Technical Environment

| Component | Choice |
|---|---|
| CPU architecture | x86_64 |
| Main language | C |
| Low-level language | Assembly |
| Firmware | UEFI |
| Bootloader | Limine v12.11.3 |
| Compiler | Clang/LLVM (planned) |
| Linker | LLD (planned) |
| Main emulator | QEMU |
| QEMU firmware | OVMF |
| Additional environment | VMware |
| Debugger | GDB |

Exact versions of compilers, tools, and dependencies must be pinned in the build documentation.

## 4. Limine Boot Contract

### 4.1 Reference Version

The reference bootloader version is Limine v12.11.3.

Inspected commit:

`7166c8600f2aba95b4ea171f4cf4131515f8ea1e`

The source code defines:

`SUPPORTED_BASE_REVISION 6`

Base Revision 6 is therefore supported by this version of Limine.

The project must retain an exact reference to this version to avoid unintended changes in boot behavior.

### 4.2 Base Revision Tag

The kernel must contain exactly one Base Revision Tag.

The tag consists of three 64-bit words.

Its exact structure, initial values, and alignment must be confirmed against the protocol revision associated with Limine v12.11.3 before implementation.

Target decisions:

- Request Base Revision 6.
- Keep the tag inside the loaded image.
- Guarantee the required alignment.
- Prevent the linker from discarding it.
- Do not place it exclusively in the BSS.

### 4.3 Post-boot Verification

After control is transferred to the kernel, the kernel must verify the values modified by Limine.

Expected result for our configuration:

| Value | Expected result |
|---|---|
| First word | Protocol magic |
| Second word | 6 |
| Third word | 0 |

These checks must be performed separately.

If the contract is not satisfied:

1. Print an error message through COM1.
2. Halt the kernel.
3. Do not continue normal initialization.

The implementation must account for the fact that Limine modifies these values before transferring control.

## 5. ELF Format and Linker

### 5.1 Format

The kernel will be produced as an ELF executable suitable for x86_64.

Its `PT_LOAD` segments must contain all sections required for execution.

### 5.2 BSS

Uninitialized data will be placed in the BSS.

According to ELF rules, when a segment's memory size is greater than its file size, the additional memory region must be initialized to zero by the loader.

Limine's actual behavior must be verified with a dedicated test.

### 5.3 Sections

The intended logical separation is:

- Executable code.
- Read-only data.
- Writable data.
- BSS.
- Boot protocol data.

The Base Revision Tag must be explicitly retained by the linker script.

Using `KEEP` will be considered to prevent removal during section garbage collection.

The final section name remains undecided until the protocol is verified.

### 5.4 Kernel Address

A higher-half kernel address is planned.

The proposed initial link address is:

`0xffffffff80000000`

This address will only be adopted definitively after checking compatibility with the pinned protocol revision and linker script.

## 6. Assembly Entry Point

Planned file:

`kernel/arch/x86_64/entry.S`

Its purpose is to prepare the minimal execution environment before calling the C kernel.

Responsibilities:

- Receive control from Limine.
- Respect the entry environment requirements.
- Prepare the stack for the C call.
- Clear the direction flag when required.
- Keep maskable interrupts disabled.
- Call `kmain`.
- Prevent a normal return to the bootloader.

The stack must comply with the System V x86-64 ABI before calling the C function.

Alignment must be checked in the Assembly code and in the resulting binary.

## 7. ABI and C Compilation

C code must comply with the System V x86-64 ABI for function calls.

Exact compiler options remain to be established with the selected compiler.

Design decisions for version 0.0.1:

- Disable the red zone using `-mno-red-zone`.
- Temporarily disable FP/SIMD instructions.
- Do not use dynamic memory allocation.
- Avoid dependencies on a standard library.
- Do not assume interrupts are available.

Final compiler options must be validated against the generated binary.

Temporarily disabling FP/SIMD does not constitute a permanent restriction for CantorKernel.

The kernel may use these instructions in the future after the relevant processor state has been initialized correctly.

## 8. COM1 Initialization

Planned driver:

`kernel/drivers/serial/com1.c`

Its interface will be defined in:

`kernel/include/cantor/serial.h`

Objective:

Allow the kernel to send characters through the COM1 serial port.

Serial output is intended for kernel debugging and status messages.

It is not yet an interactive terminal.

COM1 initialization must not require dynamic memory allocation.

## 9. Initialization Sequence

The intended initialization sequence is:

1. UEFI starts.
2. Limine loads the kernel.
3. Limine prepares the boot environment.
4. The `entry.S` entry point receives control.
5. The stack is prepared for the C call.
6. `kmain` executes.
7. COM1 is initialized.
8. The Base Revision Tag is verified.
9. `Welcome to Cantor OS` is sent through serial output.
10. The kernel enters its halt loop.

If protocol verification fails, the kernel prints an error message and halts.

## 10. Interrupts and IDT

Version 0.0.1 will not implement a complete interrupt management system.

The IDT will be initialized in a later milestone.

Known limitation:

An unhandled processor exception may cause a triple fault and reset the machine.

The kernel must therefore minimize operations performed before an IDT is installed.

This limitation must be clearly documented in test reports.

## 11. File Architecture

Target structure for the first kernel:

```text
cantor-os/
├── include/
│   └── cantor/
│       └── boot_info.h
├── kernel/
│   ├── arch/
│   │   └── x86_64/
│   │       └── entry.S
│   ├── core/
│   │   └── kernel.c
│   ├── drivers/
│   │   └── serial/
│   │       └── com1.c
│   ├── include/
│   │   └── cantor/
│   │       └── serial.h
│   ├── linker.ld
│   └── README.md
├── tests/
│   ├── README.md
│   └── TEST_LOG.md
└── tools/
    └── README.md
```

This structure covers the first kernel only. Additional directories will be introduced when development of new subsystems actually begins.

## 12. Validation Criteria

Version 0.0.1 will be considered functional when all the following criteria are satisfied:

- [ ] The project compiles without errors.
- [ ] The ELF file is valid.
- [ ] The Base Revision Tag is present in the loaded image.
- [ ] Limine accepts the kernel.
- [ ] UEFI successfully boots the image.
- [ ] The Assembly entry point executes.
- [ ] The handoff to `kmain` works.
- [ ] COM1 is initialized correctly.
- [ ] Base Revision 6 is verified.
- [ ] `Welcome to Cantor OS` appears in serial output.
- [ ] The kernel remains operational after displaying the message.
- [ ] No unexpected reboot occurs.

No criterion may be marked as validated without an actual test.

## 13. Testing Strategy

Testing will primarily be performed using QEMU with UEFI OVMF firmware.

VMware will be used as an additional verification platform.

Test reports must specify:

- Environment used.
- Virtual machine configuration.
- Tool versions.
- Expected result.
- Actual result.
- Observed issues.
- Applied fixes.

Tests belonging to the same major development milestone must be grouped into a single log section.

## 14. Open Issues

The following points must be verified before this specification is considered final:

1. Exact relationship between Limine commit `7166c86` and its associated `limine-protocol` revision.
2. Exact Base Revision Tag definition in that revision.
3. Exact tag alignment and placement requirements.
4. x86-64 entry contract in the corresponding protocol revision.
5. Exact guarantees concerning the stack and CPU state.
6. Limine's actual BSS initialization behavior.
7. Final kernel link address.
8. Final linker script.
9. Final compiler options.
10. Validation of the generated ELF binary.

These points must not be considered implemented or validated before verification.

## 15. Development Rules

- No component may be declared complete without validation.
- Interfaces between components must be documented.
- Major architectural changes must be justified.
- Important decisions must be recorded in `docs/adr/`.
- Tests must be reproducible.
- Important issues and fixes must be recorded.
- External dependencies must be identified and versioned.
- Contributors must be able to understand the purpose of every file.

## 16. Milestone Objective

At the end of CantorKernel 0.0.1, the kernel must be able to boot through Limine, execute its C code, and produce a confirmation message through COM1.

This first milestone will serve as the foundation for future CantorKernel features.

**An ISO will not be considered ready for publication simply because it boots once. Reproducible tests and sufficient documentation will be required.**
