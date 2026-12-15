#ifndef CORE_HPP
#define CORE_HPP
#include "basic_components.hpp"
#include "memory.hpp"
#include "v_alu.hpp"
namespace cpu_components {
class core_8b {
private:
  bus bus_16b1_in_, bus_16b1_out_;
  net net1_, net2_;
  arithmetic_logic_unit_8b alu_8b_;
  std::array<memory_components::gated_latch, 1024> cache1;
};
} // namespace cpu_components
#endif