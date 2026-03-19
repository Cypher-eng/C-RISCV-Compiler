#pragma once

#include <string>

#include "ast_type_specifier.hpp"

namespace ast {

bool IsTypedefName(const std::string& name);
void AddTypedefName(const std::string& name, TypeSpecifier type,
                    bool is_pointer = false);
TypeSpecifier GetTypedefType(const std::string& name);
bool IsTypedefPointer(const std::string& name);

}  // namespace ast
