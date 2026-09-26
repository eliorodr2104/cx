// A block literal in a method sees the receiver's members by name, and
// captures `self` like any other variable of the method.
// RUN: %clang -x cx -std=gnu17 -fblocks -fsyntax-only -Xclang -verify %s
// RUN: %clang -x cx -std=gnu17 -fblocks -S -emit-llvm -o - %s | FileCheck %s
// expected-no-diagnostics

#module Blocks

typedef struct Counter {
  int value
  void bump(int n) { value += n }
  // CHECK-LABEL: define {{.*}}Counter{{.*}}twice
  // CHECK: store ptr %{{.*}}, ptr %block.captured
  void twice(void) {
    void (^again)(void) = ^{ value = value + 1; bump(1); };
    again();
  }
} Counter

void use(Counter *c) { c->twice() }
