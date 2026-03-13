#include "ast_array_declaration.hpp"

namespace ast {

void ArrayDeclaration::EmitRISC(std::ostream&, Context& context) const {
  context.DeclareLocal(identifier_, size_ * 4);
}

void ArrayDeclaration::Print(std::ostream& stream) const {
  stream << "int " << identifier_ << "[" << size_ << "];" << std::endl;
}

}  // namespace ast

