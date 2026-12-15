#ifndef COMPONENTS_GLOBALS_H
#define COMPONENTS_GLOBALS_H
#include <iostream>
#include <stdint.h>
#include <string>
#include <unordered_map>
namespace cpu_components {
enum class bits : uint8_t { HIGH = 1, LOW = 0 };
}
enum class debugging_cpu_component {
  xor_gate,
  and_gate,
  not_gate,
  or_gate,
  full_adder,
  full_subtractor,
  parallel_adder,
  parallel_subtractor
};
inline std::unordered_map<debugging_cpu_component, std::string>
    component_name_map{
        {debugging_cpu_component::xor_gate, "XOR gate"},
        {debugging_cpu_component::and_gate, "AND gate"},
        {debugging_cpu_component::not_gate, "NOT gate"},
        {debugging_cpu_component::or_gate, "OR gate"},
        {debugging_cpu_component::full_adder, "Full adder"},
        {debugging_cpu_component::full_subtractor, "Full subtractor"},
        {debugging_cpu_component::parallel_adder, "Parallel adder"},
        {debugging_cpu_component::parallel_subtractor, "Parallel subtractor"}};

inline void debug_print(std::string &debug_message,
                        debugging_cpu_component component) {
  std::cerr << "ERROR(" << component_name_map[component]
            << "): " << debug_message;
}
#endif