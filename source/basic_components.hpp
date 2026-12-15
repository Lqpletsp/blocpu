// includes logic gates and nets (wires)
#ifndef BASIC_COMPONENTS_HPP
#define BASIC_COMPONENTS_HPP
#include "components_globals.h"
#include <vector>
namespace cpu_components {
class net {
private:
  bits signal_;

public:
  net(bits signal = bits::LOW) : signal_(signal) {}
  void change_signal(const bits &new_signal) { signal_ = new_signal; }
  bits get_signal() { return signal_; }
};
class bus {
private:
  std::vector<net *> nets_;

public:
  bus(size_t width) : nets_(width, nullptr) {};
  size_t get_bus_size() { return nets_.size(); }

  void set_line(size_t net_idx, net *wire) {
    if (net_idx < nets_.size())
      nets_[net_idx] = wire;
  }
  net *get_line(size_t net_idx) {
    return (net_idx > nets_.size()) ? nullptr : nets_.at(net_idx);
  }
  void change_line(size_t net_idx, bits signal) {
    if (net_idx <= nets_.size() && nets_[net_idx] != nullptr)
      nets_.at(net_idx)->change_signal(signal);
  }
};
class not_gate {
private:
  bits result_;
  net *in_, *out_;

public:
  not_gate(net *in, net *out) : in_(in), out_(out) {};
  void eval() {
    if (!in_ || !out_) {
      return;
    }
    result_ = (in_->get_signal() == bits::HIGH) ? bits::LOW : bits::HIGH;
    out_->change_signal(result_);
  }
};
class or_gate {
private:
  bits result_;
  net *in_A_, *in_B_, *out_;

public:
  or_gate(net *in_A, net *in_B, net *out)
      : in_A_(in_A), in_B_(in_B), out_(out) {};
  void eval() {
    if (!in_A_ || !out_ || !in_B_) {
      return;
    }
    result_ = (in_A_->get_signal() == bits::HIGH)   ? bits::HIGH
              : (in_B_->get_signal() == bits::HIGH) ? bits::HIGH
                                                    : bits::LOW;
    out_->change_signal(result_);
  }
};
class and_gate {
private:
  bits result_;
  net *in_A_, *in_B_, *out_;

public:
  and_gate(net *in_A, net *in_B, net *out)
      : in_A_(in_A), in_B_(in_B), out_(out) {};
  void eval() {
    if (!in_A_ || !out_ || !in_B_) {
      return;
    }
    result_ = (in_A_->get_signal() == bits::LOW)   ? bits::LOW
              : (in_B_->get_signal() == bits::LOW) ? bits::LOW
                                                   : bits::HIGH;
    out_->change_signal(result_);
  }
};
class xor_gate {
private:
  bits result_;
  net *in_A_, *in_B_, *out_;

public:
  xor_gate(net *in_A, net *in_B, net *out)
      : in_A_(in_A), in_B_(in_B), out_(out) {};
  void eval() {
    if (!in_A_ || !out_ || !in_B_) {
      return;
    }
    result_ = ((in_A_->get_signal() == bits::LOW &&
                in_B_->get_signal() == bits::LOW) ||
               (in_A_->get_signal() == bits::HIGH &&
                in_B_->get_signal() == bits::HIGH))
                  ? bits::LOW
                  : bits::HIGH;
    out_->change_signal(result_);
  }
};
} // namespace cpu_components
#endif