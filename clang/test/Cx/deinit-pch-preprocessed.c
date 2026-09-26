// A PCH built from preprocessed input keeps the owners its line markers name.
// RUN: rm -rf %t && mkdir -p %t
// RUN: %clang -x cx-header -E %S/Inputs/cx-resource.h -o %t/r.i
// RUN: %clang_cc1 -x cx-header-cpp-output -emit-pch -o %t/r.pch %t/r.i
// RUN: %clang_cc1 -x cx -include-pch %t/r.pch -verify -emit-llvm -o - %s | FileCheck %s
// expected-no-diagnostics

#module Shared

// CHECK-LABEL: define {{.*}}use
// CHECK: call void @"_ZN6Handle{{[0-9]+}}_Cx0$Shared$initEP6Handlei"
int use(void) {
  Handle h = Handle(3)
  return h.id
}
