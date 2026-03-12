#include "ast_assignment.hpp"

namespace ast {

void Assignment::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (expression_ != nullptr) {
      expression_->EmitRISC(stream, context);
    }
    return;
  }

  if (expression_ != nullptr) {
    expression_->EmitRISC(stream, context);
    int offset = context.LookupLocal(identifier_);
    stream << "sw t0, " << offset << "(s0)" << std::endl;
  }
}

void Assignment::Print(std::ostream& stream) const {
  stream << identifier_ << " = ";
  if (expression_ != nullptr) {
    expression_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
