#include "ast_global_declaration.hpp"

#include <stdexcept>

#include "ast_constant.hpp"

namespace ast {

void GlobalDeclaration::EmitRISC(std::ostream& stream, Context& context) const {
  int bytes = 4;
  switch (type_) {
    case TypeSpecifier::CHAR:
      bytes = 1;
      break;
    case TypeSpecifier::INT:
      bytes = 4;
      break;
    case TypeSpecifier::FLOAT:
      bytes = 4;
      break;
    case TypeSpecifier::DOUBLE:
      bytes = 8;
      break;
    case TypeSpecifier::VOID:
      bytes = 1;
      break;
  }

  if (!context.IsGlobal(identifier_)) {
    context.DeclareGlobalScalar(identifier_, bytes, type_);
  }

  if (context.collect_only) {
    return;
  }

  stream << ".data" << std::endl;
  stream << ".globl " << identifier_ << std::endl;
  stream << identifier_ << ":" << std::endl;

  if (initializer_ != nullptr) {
    const auto* int_const =
        dynamic_cast<const IntConstant*>(initializer_.get());
    if (int_const == nullptr) {
      throw std::runtime_error(
          "global initializer must be an integer constant");
    }
    if (bytes == 1) {
      stream << ".byte ";
    } else {
      stream << ".word ";
    }
    int_const->Print(stream);
    stream << std::endl;
  } else {
    if (bytes == 1) {
      stream << ".byte 0" << std::endl;
    } else {
      stream << ".word 0" << std::endl;
    }
  }
}

void GlobalDeclaration::Print(std::ostream& stream) const {
  stream << type_ << " " << identifier_;
  if (initializer_ != nullptr) {
    stream << " = ";
    initializer_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
