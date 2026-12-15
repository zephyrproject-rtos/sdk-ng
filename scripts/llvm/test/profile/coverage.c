// Run an instrumented program, write its profile to a file through semihosting
// and check the resulting coverage.

// RUN: rm -rf %t && mkdir -p %t && cd %t

// RUN: %clang --target=armv6m-none-eabi -mfpu=none %cov_args %link_args %s -o v6m.elf
// RUN: %run_qemu --qemu-command qemu-system-arm --qemu-machine mps2-an385 v6m.elf
// RUN: llvm-profdata merge -o v6m.profdata out.profraw
// RUN: llvm-cov show v6m.elf -instr-profile=v6m.profdata | FileCheck %s

// RUN: rm out.profraw
// RUN: %clang --target=armv7m-none-eabi -mfpu=none %cov_args %link_args %s -o v7m.elf
// RUN: %run_qemu --qemu-command qemu-system-arm --qemu-machine mps2-an385 v7m.elf
// RUN: llvm-profdata merge -o v7m.profdata out.profraw
// RUN: llvm-cov show v7m.elf -instr-profile=v7m.profdata | FileCheck %s

// RUN: rm out.profraw
// RUN: %clang --target=aarch64-none-elf %cov_args %link_args %s -o a64.elf
// RUN: %run_qemu --qemu-command qemu-system-aarch64 --qemu-machine virt --qemu-cpu cortex-a57 a64.elf
// RUN: llvm-profdata merge -o a64.profdata out.profraw
// RUN: llvm-cov show a64.elf -instr-profile=a64.profdata | FileCheck %s

// RUN: rm out.profraw
// RUN: %clang --target=riscv32-none-elf -march=rv32imac_zicsr_zifencei -mabi=ilp32 %cov_args %link_args %s -o rv32.elf
// RUN: %run_qemu --qemu-command qemu-system-riscv32 --qemu-machine none --qemu-cpu rv32 --qemu-params=-m:1G rv32.elf
// RUN: llvm-profdata merge -o rv32.profdata out.profraw
// RUN: llvm-cov show rv32.elf -instr-profile=rv32.profdata | FileCheck %s

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

uint64_t __llvm_profile_get_size_for_buffer(void);
int __llvm_profile_write_buffer(char *buffer);

__attribute__((noinline)) int classify(int x) {
  if (x < 0)
    return -1; // CHECK: {{\| +3\|}} return -1;
  if (x > 100)
    return 2; // CHECK: {{\| +0\|}} return 2;
  return 1;   // CHECK: {{\| +7\|}} return 1;
}

int main(void) {
  for (int i = -3; i < 7; i++)
    classify(i);

  size_t size = __llvm_profile_get_size_for_buffer();
  char *buffer = malloc(size);
  if (!buffer || __llvm_profile_write_buffer(buffer))
    return 1;
  FILE *f = fopen("out.profraw", "wb");
  if (!f || fwrite(buffer, 1, size, f) != size || fclose(f))
    return 1;
  return 0;
}
