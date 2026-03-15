#include "ast_pointer_assignment.hpp"

namespace ast {

void PointerAssignment::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (expression_ != nullptr) {
      expression_->EmitRISC(stream, context);
    }
    return;
  }

  int ptr_offset = context.LookupLocal(pointer_name_);

  expression_->EmitRISC(stream, context);
  stream << "mv t1, t0" << std::endl;
  stream << "lw t0, " << ptr_offset << "(s0)" << std::endl;
  stream << "sw t1, 0(t0)" << std::endl;
  stream << "mv t0, t1" << std::endl;
  context.is_float_expr = false;
  context.is_double_expr = false;
}

void PointerAssignment::Print(std::ostream& stream) const {
  stream << "*" << pointer_name_ << " = ";
  if (expression_ != nullptr) {
    expression_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
