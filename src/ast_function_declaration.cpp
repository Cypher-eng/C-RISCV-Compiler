#include "ast_function_declaration.hpp"

namespace ast {

void FunctionDeclaration::EmitRISC(std::ostream&, Context&) const {
}

void FunctionDeclaration::Print(std::ostream& stream) const {
  stream << return_type_ << " " << function_name_ << "(";
  if (parameters_ != nullptr) {
    parameters_->Print(stream);
  }
  stream << ");" << std::endl;
}

}  // namespace ast
