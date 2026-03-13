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

    try {
      int offset = context.LookupLocal(identifier_);
      stream << "sw t0, " << offset << "(s0)" << std::endl;
      return;
    } catch (...) {
    }

    if (context.IsGlobal(identifier_)) {
      stream << "la t1, " << identifier_ << std::endl;
      stream << "sw t0, 0(t1)" << std::endl;
      return;
    }

    throw std::runtime_error("unknown identifier: " + identifier_);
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

