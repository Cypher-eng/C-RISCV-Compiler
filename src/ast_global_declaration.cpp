#include "ast_global_declaration.hpp"
#include "ast_constant.hpp"

#include <stdexcept>

namespace ast {

void GlobalDeclaration::EmitRISC(std::ostream& stream, Context& context) const {
  if (!context.IsGlobal(identifier_)) {
    context.DeclareGlobalScalar(identifier_);
  }

  if (context.collect_only) {
    return;
  }

  stream << ".data" << std::endl;
  stream << ".globl " << identifier_ << std::endl;
  stream << identifier_ << ":" << std::endl;

  if (initializer_ != nullptr) {
    const auto* int_const = dynamic_cast<const IntConstant*>(initializer_.get());
    if (int_const == nullptr) {
      throw std::runtime_error("global initializer must be an integer constant");
    }
    stream << ".word ";
    int_const->Print(stream);
    stream << std::endl;
  } else {
    stream << ".word 0" << std::endl;
  }
}

void GlobalDeclaration::Print(std::ostream& stream) const {
  stream << "int " << identifier_;
  if (initializer_ != nullptr) {
    stream << " = ";
    initializer_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
