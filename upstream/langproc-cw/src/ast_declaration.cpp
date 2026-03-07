#include "ast_declaration.hpp"

namespace ast {

void Declaration::EmitRISC(std::ostream&, Context& context) const {
  context.DeclareLocal(identifier_);
}

void Declaration::Print(std::ostream& stream) const {
  stream << "int " << identifier_ << ";" << std::endl;
}

}  // namespace ast
