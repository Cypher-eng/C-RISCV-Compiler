#pragma once

#include <string>

namespace ast {

bool IsEnumConstantName(const std::string& name);
int GetEnumConstantValue(const std::string& name);
void AddEnumConstant(const std::string& name, int value);

}  // namespace ast
