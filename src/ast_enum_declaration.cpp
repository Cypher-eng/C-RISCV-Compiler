#include "ast_enum_declaration.hpp"

namespace ast {

void EnumDeclaration::EmitRISC(std::ostream&, Context&) const {}

void EnumDeclaration::Print(std::ostream& stream) const {
  stream << "enum;" << std::endl;
}

}  // namespace ast
