#include "ast_typedef_declaration.hpp"

namespace ast {

void TypedefDeclaration::EmitRISC(std::ostream&, Context&) const {}

void TypedefDeclaration::Print(std::ostream& stream) const {
  stream << "typedef " << type_ << " " << alias_ << ";" << std::endl;
}

}  // namespace ast
