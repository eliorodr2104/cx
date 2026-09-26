// Each Cx feature can be tested with __has_feature, and none exists in C.
// RUN: %clang -x cx -fsyntax-only -Xclang -verify %s
// RUN: %clang -x c -fsyntax-only -Xclang -verify %s -DPLAIN_C
// expected-no-diagnostics

#ifdef PLAIN_C
#if __has_feature(cx) || __has_feature(cx_defer) || __has_feature(cx_deinit)
#error "no Cx feature exists in C"
#endif
#else
#if !__has_feature(cx) || !__has_feature(cx_var_let) || \
    !__has_feature(cx_modules) || !__has_feature(cx_labels) || \
    !__has_feature(cx_overloads) || !__has_feature(cx_methods) || \
    !__has_feature(cx_access_control) || !__has_feature(cx_initializers) || \
    !__has_feature(cx_optional_semicolons) || !__has_feature(cx_tuples) || \
    !__has_feature(cx_enums) || !__has_feature(cx_payload_enums) || \
    !__has_feature(cx_pattern_matching) || !__has_feature(cx_option_sets) || \
    !__has_feature(cx_defer) || !__has_feature(cx_definite_initialization) || \
    !__has_feature(cx_deinit) || !__has_feature(cx_consuming)
#error "a Cx feature is missing"
#endif
#endif
