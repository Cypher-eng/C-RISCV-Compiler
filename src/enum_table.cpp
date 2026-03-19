#include "enum_table.hpp"

#include <stdexcept>
#include <unordered_map>

namespace ast {

static std::unordered_map<std::string, int> enum_table;

bool IsEnumConstantName(const std::string& name) {
  return enum_table.find(name) != enum_table.end();
}

int GetEnumConstantValue(const std::string& name) {
  auto it = enum_table.find(name);
  if (it == enum_table.end()) {
    throw std::runtime_error("unknown enum constant");
  }
  return it->second;
}

void AddEnumConstant(const std::string& name, int value) {
  enum_table[name] = value;
}

}  // namespace ast
