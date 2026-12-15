// Check that programs using both the libc and the AEABI memory functions link.
// The latter are defined by libc and compiler-rt, which must not conflict.

// RUN: %clang --target=armv6m-none-eabi -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=armv7m-none-eabi -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=armv7a-none-eabi -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=armv7r-none-eabi -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=armv8m.main-none-eabi -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=armv8m.main-none-eabihf -mfpu=fpv5-sp-d16 %link_args %s -o %t.elf
// RUN: %clang --target=armv8.1m.main-none-eabihf -march=armv8.1m.main+mve -mfpu=none %link_args %s -o %t.elf
// RUN: %clang --target=aarch64-none-elf %link_args %s -o %t.elf
// RUN: %clang --target=riscv32-none-elf -march=rv32imac_zicsr_zifencei -mabi=ilp32 %link_args %s -o %t.elf
// RUN: %clang --target=riscv64-none-elf -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany %link_args %s -o %t.elf

#include <stdio.h>
#include <string.h>

struct s {
  int a[40];
} g, h;
char b[64], c[64];

int main(int argc, char **argv) {
  struct s l = g;
  struct s z = {0};

  l.a[argc] = 1;
  h = l;
  g = z;
  memcpy(b, c, (size_t)argc * 7);
  memmove(b + 1, b, (size_t)argc * 5);
  memset(c, argc, sizeof(c));
  printf("%d %s\n", l.a[1], b);
  return 0;
}
