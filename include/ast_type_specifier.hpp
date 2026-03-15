#pragma once

#include <stdexcept>
#include <string_view>

namespace ast {

enum class TypeSpecifier { CHAR, INT, FLOAT, DOUBLE, VOID };

template <typename LogStream>
LogStream& operator<<(LogStream& ls, const TypeSpecifier& type) {
  const auto TypeToString = [&type] {
    switch (type) {
      case TypeSpecifier::CHAR:
        return "char";
      case TypeSpecifier::INT:
        return "int";
      case TypeSpecifier::FLOAT:
        return "float";
      case TypeSpecifier::DOUBLE:
        return "double";
      case TypeSpecifier::VOID:
        return "void";
    }
    throw std::runtime_error("Unexpected type specifier");
  };
  return ls << TypeToString();
}

}  // namespace ast
