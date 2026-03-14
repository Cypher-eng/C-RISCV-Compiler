#include "ast_global_array_declaration.hpp"

namespace ast {

void GlobalArrayDeclaration::EmitRISC(std::ostream& stream, Context& context) const {
  if (!context.IsGlobal(identifier_)) {
    context.DeclareGlobalArray(identifier_, size_);
  }

  if (context.collect_only) {
    return;
  }

  stream << ".data" << std::endl;
  stream << ".globl " << identifier_ << std::endl;
  stream << identifier_ << ":" << std::endl;

  for (int i = 0; i < size_; ++i) {
    stream << ".word 0" << std::endl;
  }
}

void GlobalArrayDeclaration::Print(std::ostream& stream) const {
  stream << "int " << identifier_ << "[" << size_ << "];" << std::endl;
}

}  // namespace ast
