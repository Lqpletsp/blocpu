#ifndef COMPONENTS_GLOBALS_H
#define COMPONENTS_GLOBALS_H
#include <iostream>
#include <stdint.h>
#include <string>
#include <unordered_map>
namespace cpu_components {
enum class bits : uint8_t { HIGH = 1, LOW = 0 };
}
enum isa : uint8_t {
  // cr: constant-register
  // rc: register-constant
  // ar: address-register
  // ra: register-address
  add_cr,
  add_rc,
  add_ar,
  add_ra,
  min_cr,
  min_rc,
  min_ar,
  min_ra,
  set_cr,
  set_rc,
  set_ar,
  set_ra,
};

#endif