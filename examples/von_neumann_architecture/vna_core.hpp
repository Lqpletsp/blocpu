#ifndef CORE_HPP
#define CORE_HPP
#include "../../source/modular_parts/memory.hpp"
#include "../../source/modular_parts/vcpu_parts/basic_components.hpp"
#include "../../source/modular_parts/vcpu_parts/v_alu.hpp"
namespace vna {
class core_8b {
private:
  cpu_components::bus bus_16b1_in_, bus_16b1_out_;
  cpu_components::net net1_in_, net2_in_, net3_in_, net4_out_;
  cpu_components::arithmetic_logic_unit_8b alu_8b_;
  std::array<memory_components::register_8b, 1024> cache1_;

public:
  core_8b()
      : bus_16b1_in_(16), bus_16b1_out_(16), net1_in_(), net2_in_(), net3_in_(),
        net4_out_(), alu_8b_(&bus_16b1_in_, &bus_16b1_out_, &net1_in_,
                             &net2_in_, &net3_in_, &net4_out_),
        cache1_{} {};
};

} // namespace vna
#endif