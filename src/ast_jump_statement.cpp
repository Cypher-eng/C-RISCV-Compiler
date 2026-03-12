#include "ast_jump_statement.hpp"

namespace ast {

void ReturnStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (expression_ != nullptr) {
      expression_->EmitRISC(stream, context);
    }
    return;
  }

  if (expression_ != nullptr) {
    expression_->EmitRISC(stream, context);
    stream << "mv a0, t0" << std::endl;
  } else {
    stream << "li a0, 0" << std::endl;
  }

  stream << "j .Lreturn_" << context.current_function_name << std::endl;
}

void ReturnStatement::Print(std::ostream& stream) const {
  stream << "return";
  if (expression_ != nullptr) {
    stream << " ";
    expression_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
