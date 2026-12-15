// Check that programs linked with ELD run, and that ELD was really used.

// REQUIRES: eld

// RUN: %clang --target=armv6m-none-eabi -mfpu=none -fuse-ld=eld %link_args %s -lc -lsemihost -o %t.elf
// RUN: llvm-readelf -p .comment %t.elf | FileCheck --check-prefix=ELD %s
// RUN: %run_qemu --qemu-command qemu-system-arm --qemu-machine mps2-an385 %t.elf | FileCheck %s

// RUN: %clang --target=armv7m-none-eabi -mfpu=none -fuse-ld=eld %link_args %s -lc -lsemihost -o %t.elf
// RUN: %run_qemu --qemu-command qemu-system-arm --qemu-machine mps2-an385 %t.elf | FileCheck %s

// RUN: %clang --target=aarch64-none-elf -fuse-ld=eld %link_args %s -lc -lsemihost -o %t.elf
// RUN: %run_qemu --qemu-command qemu-system-aarch64 --qemu-machine virt --qemu-cpu cortex-a57 %t.elf | FileCheck %s

// RUN: %clang --target=riscv32-none-elf -march=rv32imac_zicsr_zifencei -mabi=ilp32 -fuse-ld=eld %link_args %s -lc -lsemihost -o %t.elf
// RUN: %run_qemu --qemu-command qemu-system-riscv32 --qemu-machine none --qemu-cpu rv32 --qemu-params=-m:1G %t.elf | FileCheck %s

// RUN: %clang --target=riscv64-none-elf -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany -fuse-ld=eld %link_args %s -lc -lsemihost -o %t.elf
// RUN: %run_qemu --qemu-command qemu-system-riscv64 --qemu-machine none --qemu-cpu rv64 --qemu-params=-m:1G %t.elf | FileCheck %s

#include <stdio.h>
#include <string.h>

// ELD: Linker: ELD

int data = 42;
int bss[16];
char dst[16];

int main(void) {
  memcpy(dst, "hello", (size_t)data - 36);
  // CHECK: hello 42 0
  printf("%s %d %d\n", dst, data, bss[3]);
  return 0;
}
