#include "ast_sizeof.hpp"

namespace ast {

void SizeOfType::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  switch (type_) {
    case TypeSpecifier::CHAR:
      stream << "li t0, 1" << std::endl;
      break;
    case TypeSpecifier::INT:
      stream << "li t0, 4" << std::endl;
      break;
    case TypeSpecifier::FLOAT:
      stream << "li t0, 4" << std::endl;
      break;
    case TypeSpecifier::DOUBLE:
      stream << "li t0, 8" << std::endl;
      break;
    case TypeSpecifier::VOID:
      stream << "li t0, 1" << std::endl;
      break;
  }
  context.is_float_expr = false;
  context.is_double_expr = false;
}

void SizeOfType::Print(std::ostream& stream) const {
  stream << "sizeof(" << type_ << ")";
}

void SizeOfIdentifier::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  try {
    const auto& info = context.LookupLocalInfo(identifier_);
    stream << "li t0, " << info.bytes << std::endl;
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  } catch (...) {
  }

  try {
    const auto& info = context.LookupGlobalInfo(identifier_);
    stream << "li t0, " << info.bytes << std::endl;
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  } catch (...) {
  }

  throw std::runtime_error("unknown identifier in sizeof");
}

void SizeOfIdentifier::Print(std::ostream& stream) const {
  stream << "sizeof(" << identifier_ << ")";
}

}  // namespace ast
