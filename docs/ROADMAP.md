
# Cantor OS — Roadmap

This roadmap describes the planned development milestones of Cantor OS.

All milestones are objectives, not completed features.

## Phase 0 — Foundation

- [ ] Establish the project structure.
- [ ] Define the system architecture.
- [ ] Set up the development toolchain.
- [ ] Configure QEMU and UEFI testing.
- [ ] Establish automated build checks.
- [ ] Document development and contribution rules.

## Phase 1 — First Boot

**Target: 0.0.1**

- [ ] Implement the UEFI boot process using Limine.
- [ ] Load the Cantor kernel.
- [ ] Implement the x86_64 Assembly entry point.
- [ ] Establish the Assembly-to-C handoff.
- [ ] Initialize COM1 serial output.
- [ ] Verify the Limine Base Revision contract.
- [ ] Install a minimal IDT.
- [ ] Handle basic processor exceptions.
- [ ] Display the first Cantor OS message.
- [ ] Enter a controlled halt loop.
- [ ] Validate the first boot in QEMU.

## Phase 2 — Kernel Foundations

**Target: 0.0.2 – 0.0.4**

- [ ] Improve kernel initialization.
- [ ] Implement physical memory management.
- [ ] Implement virtual memory management.
- [ ] Develop the interrupt management subsystem.
- [ ] Add hardware interrupt handling.
- [ ] Implement basic CPU management.
- [ ] Improve kernel exception handling.

## Phase 3 — System Core

**Target: 0.0.5 – 0.0.9**

- [ ] Device management.
- [ ] Basic storage support.
- [ ] Task and process management.
- [ ] System call interface.
- [ ] Kernel synchronization primitives.

## Phase 4 — First User Environment

**Target: 0.1.0**

- [ ] Initial user-space environment.
- [ ] CantorShell.
- [ ] Basic system commands.
- [ ] First usable experimental environment.

## Long-Term Goals

- Networking.
- Filesystem improvements.
- Security architecture.
- Application ecosystem.
- Desktop environment.
- Server environment.
- Performance optimization.

---

**Cantor OS — Built from the ground up.**
