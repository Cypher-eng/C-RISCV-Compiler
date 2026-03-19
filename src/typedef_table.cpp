#include "typedef_table.hpp"

#include <stdexcept>
#include <unordered_map>

namespace ast {

struct TypedefInfo {
  TypeSpecifier type;
  bool is_pointer;
};

static std::unordered_map<std::string, TypedefInfo> typedef_table;

bool IsTypedefName(const std::string& name) {
  return typedef_table.find(name) != typedef_table.end();
}

void AddTypedefName(const std::string& name, TypeSpecifier type,
                    bool is_pointer) {
  typedef_table[name] = TypedefInfo{type, is_pointer};
}

TypeSpecifier GetTypedefType(const std::string& name) {
  auto it = typedef_table.find(name);
  if (it == typedef_table.end()) {
    throw std::runtime_error("unknown typedef name");
  }
  return it->second.type;
}

bool IsTypedefPointer(const std::string& name) {
  auto it = typedef_table.find(name);
  if (it == typedef_table.end()) {
    throw std::runtime_error("unknown typedef name");
  }
  return it->second.is_pointer;
}

}  // namespace ast
