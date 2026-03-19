#include "ast_typedef_declaration.hpp"

namespace ast {

void TypedefDeclaration::EmitRISC(std::ostream&, Context&) const {}

void TypedefDeclaration::Print(std::ostream& stream) const {
  stream << "typedef " << type_ << " ";
  if (is_pointer_) {
    stream << "*";
  }
  stream << alias_ << ";" << std::endl;
}

}  // namespace ast
