#ifndef RAM_HPP
#define RAM_HPP
#include "basic_components.hpp"
#include <array>
namespace memory_components {
class gated_latch {
private:
  cpu_components::net write_enable_, data_net_;
  cpu_components::and_gate and1_, and2_, and3_;
  cpu_components::not_gate not1_, not2_;
  cpu_components::or_gate or1_;
  cpu_components::net not1_out_, not2_out_;
  cpu_components::net and1_out_, and2_out_, and3_out_;
  cpu_components::net or1_out_;

public:
  gated_latch()
      : write_enable_(), data_net_(), not1_out_(), not2_out_(), and1_out_(),
        and2_out_(), or1_out_(), and3_out_(),
        and1_(&data_net_, &write_enable_, &and1_out_),
        not1_(&data_net_, &not1_out_),
        and2_(&not1_out_, &write_enable_, &and2_out_),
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

  void set_write_enable_net(cpu_components::bits bit) {
    write_enable_.change_signal(bit);
  }
};
class register_8b {
private:
  std::array<gated_latch, 8> gated_latches_;
};
} // namespace memory_components
#endif