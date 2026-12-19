#ifndef VNA_HC_CONTROL_UNIT_HPP
#define VNA_HC_CONTROL_UNIT_HPP
#include "../../modular_parts/basic_components.hpp"
#include "../../modular_parts/memory.hpp"
#include "stdint.h"

namespace vna {
class hc_risc_control_unit {
private:
  // risc-> reduced instruction set computer
  // hc_risc_control_unit -> hard coded risc control unit
  enum class step : uint8_t { fetch, decode, execution, write_back };

  step current_;
  cpu_components::bus *address_bus_, *data_bus_;
  cpu_components::net *control_bus_; // not a bus
  memory_components::gated_latch overflow_flag_, zero_flag_;
  memory_components::register_8b accumulator_, program_counter_,
      instruction_register_;

public:
  hc_risc_control_unit(cpu_components::bus *address_bus,
                       cpu_components::bus *data_bus,
                       cpu_components::net *control_bus)
      : address_bus_(address_bus), data_bus_(data_bus),
        control_bus_(control_bus), current_(step::fetch),
        overflow_flag_(control_bus_), zero_flag_(control_bus_),
        accumulator_(control_bus_, data_bus_),
        program_counter_(control_bus_, data_bus_),
        instruction_register_(control_bus_, data_bus_) {};
  void eval() {
    switch (current_) {
    case step::fetch:
    case step::decode:
    case step::execution:
    case step::write_back:
      break;
    }
  }
};
} // namespace vna
#endif