#ifndef CORE_HPP
#define CORE_HPP
#include "../../modular_parts/memory.hpp"
#include "../../modular_parts/vcpu_parts/basic_components.hpp"
#include "../../modular_parts/vcpu_parts/v_alu.hpp"
namespace cpu_components {
class core_8b {
private:
  bus bus_16b1_in_, bus_16b1_out_;
  net net1_in_, net2_in_, net3_in_, net4_out_;
  arithmetic_logic_unit_8b alu_8b_;
  std::array<memory_components::register_8b, 1024> cache1_;

public:
  core_8b()
      : bus_16b1_in_(16), bus_16b1_out_(16), net1_in_(), net2_in_(), net3_in_(),
        net4_out_(), alu_8b_(&bus_16b1_in_, &bus_16b1_out_, &net1_in_,
                             &net2_in_, &net3_in_, &net4_out_),
        cache1_{} {};
};

} // namespace cpu_components
#endif