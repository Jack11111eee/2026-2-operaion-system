#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "defs.h"

// Shut the machine down.
//
// The course image runs xv6 on top of OpenSBI, so there this is a single SBI
// ecall (a7 = 8, a6 = 0) to the M-mode firmware.  This repository is the
// stock MIT xv6-riscv (2020) tree: the Makefile passes "-bios none" and the
// kernel boots directly in M-mode, so no firmware sits behind us.  An S-mode
// ecall would be delegated back by medeleg and end up in the usertrap panic
// path instead of powering the machine off.
//
// We therefore use the QEMU virt test device (SiFive Test Finisher at
// 0x100000): writing 0x5555 asks QEMU to shut down, which is the same
// observable behaviour as sbi_shutdown() in the course image.
void
sbi_shutdown(void)
{
  *(volatile uint32 *)(TEST_DEVICE) = 0x5555;
  for(;;)
    ;
}
