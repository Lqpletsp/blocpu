#ifndef RAM_HPP
#define RAM_HPP
#include "basic_components.hpp"
#include "components_globals.h"
#include <array>
#include <vector>
namespace memory_components {
class gated_latch {
private:
  cpu_components::net *write_enable_, data_net_;
  cpu_components::and_gate and1_, and2_, and3_;
  cpu_components::not_gate not1_, not2_;
  cpu_components::or_gate or1_;
  cpu_components::net not1_out_, not2_out_;
  cpu_components::net and1_out_, and2_out_, and3_out_;
  cpu_components::net or1_out_;

public:
  gated_latch(cpu_components::net *write_enable)
      // to make it such that it takes pointer as a parameter
      : write_enable_(write_enable), data_net_(), not1_out_(), not2_out_(),
        and1_out_(), and2_out_(), or1_out_(), and3_out_(),
        and1_(&data_net_, write_enable_, &and1_out_),
        not1_(&data_net_, &not1_out_),
        and2_(&not1_out_, write_enable_, &and2_out_),
        not2_(&and2_out_, &not2_out_), or1_(&and1_out_, &and3_out_, &or1_out_),
        and3_(&not2_out_, &or1_out_, &and3_out_) {};
  void eval() {
    and1_.eval();
    not1_.eval();
    and2_.eval();
    not2_.eval();
    or1_.eval();
    and3_.eval();
  }
  cpu_components::bits get_data_stored() { return and3_out_.get_signal(); }

  void set_data_net(cpu_components::bits bit) { data_net_.change_signal(bit); }
};
class register_8b {
private:
private:
  cpu_components::net *write_enable_;
  std::array<gated_latch, 8> gated_latches_;
  cpu_components::bus *bus_in_;

public:
  register_8b(cpu_components::net *write_enable, cpu_components::bus *bus_in)
      : write_enable_(write_enable), bus_in_(bus_in),
        gated_latches_{{
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
            gated_latch(write_enable_),
        }} {};
  void eval() {
    if (write_enable_->get_signal() == cpu_components::bits::LOW)
      return;
    for (size_t idx = 0; idx < gated_latches_.size(); ++idx) {
      auto bus_line = bus_in_->get_line(idx)->get_signal();
      if (bus_line == gated_latches_.at(idx).get_data_stored())
        continue;
      gated_latches_.at(idx).set_data_net(bus_line);
      gated_latches_.at(idx).eval();
    }
  }
  void set_write_enable_net(cpu_components::bits bit) {
    write_enable_->change_signal(bit);
  }
  cpu_components::bits get_data_nth_latch(size_t n) {
    if (n > 7)
      return cpu_components::bits::LOW;
    return gated_latches_.at(n).get_data_stored();
  }
};
class dynamic_ram {
private:
  std::vector<cpu_components::bits> container_;
  size_t container_size_;
  cpu_components::bus *address_bus_, *data_bus_;
  cpu_components::net *write_enable_;

public:
  dynamic_ram(cpu_components::bus *address_bus, cpu_components::bus *data_bus,
              cpu_components::net *write_enable, size_t size)
      : address_bus_(address_bus), data_bus_(data_bus),
        write_enable_(write_enable), container_size_(size) {
    container_.resize(container_size_);
  };
  void get_data() {
    size_t address_bus_size = address_bus_->get_bus_size(), idx = 0;
    uint16_t ram_address;
    if (address_bus_size > sizeof(ram_address) * 8)
      return;
    while (idx < address_bus_size) {
      ram_address |=
          ((uint8_t)address_bus_->get_line(idx)->get_signal() << idx);
      ++idx;
    }
    if (ram_address > container_size_)
      return;
    // store 3 byte values in data_bus
  }
};
} // namespace memory_components
#endif