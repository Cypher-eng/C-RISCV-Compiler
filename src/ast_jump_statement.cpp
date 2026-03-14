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

    if (context.is_float_expr) {
      stream << "  fmv.s fa0, ft0\n";
    } else {
      stream << "  mv a0, t0\n";
    }
  } else {
    stream << "  li a0, 0\n";
  }

  stream << "  j .Lreturn_" << context.current_function_name << "\n";
}

void ReturnStatement::Print(std::ostream& stream) const {
  stream << "return";
  if (expression_ != nullptr) {
    stream << " ";
    expression_->Print(stream);
  }
  stream << ";\n";
}

}  // namespace ast
