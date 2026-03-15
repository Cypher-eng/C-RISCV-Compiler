#include "typedef_table.hpp"

#include <stdexcept>
#include <unordered_map>

namespace ast {

static std::unordered_map<std::string, TypeSpecifier> typedef_table;

bool IsTypedefName(const std::string& name) {
  return typedef_table.find(name) != typedef_table.end();
}

void AddTypedefName(const std::string& name, TypeSpecifier type) {
  typedef_table[name] = type;
}

TypeSpecifier GetTypedefType(const std::string& name) {
  auto it = typedef_table.find(name);
  if (it == typedef_table.end()) {
    throw std::runtime_error("unknown typedef name");
  }
  return it->second;
}

}  // namespace ast
