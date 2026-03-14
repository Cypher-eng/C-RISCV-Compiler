#include "ast_array_assignment.hpp"

namespace ast {

void ArrayAssignment::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (index_ != nullptr) {
      index_->EmitRISC(stream, context);
    }
    if (expression_ != nullptr) {
      expression_->EmitRISC(stream, context);
    }
    return;
  }

  index_->EmitRISC(stream, context);
  stream << "slli t0, t0, 2" << std::endl;
  stream << "addi sp, sp, -4" << std::endl;
  stream << "sw t0, 0(sp)" << std::endl;

  expression_->EmitRISC(stream, context);
  stream << "lw t1, 0(sp)" << std::endl;
  stream << "addi sp, sp, 4" << std::endl;

  try {
    const auto& info = context.LookupLocalInfo(identifier_);
    if (info.kind == LocalKind::Array) {
      stream << "addi t2, s0, " << info.offset << std::endl;
      stream << "add t2, t2, t1" << std::endl;
      stream << "sw t0, 0(t2)" << std::endl;
      return;
    }
    if (info.kind == LocalKind::Pointer) {
      stream << "lw t2, " << info.offset << "(s0)" << std::endl;
      stream << "add t2, t2, t1" << std::endl;
      stream << "sw t0, 0(t2)" << std::endl;
      return;
    }
    throw std::runtime_error("identifier is not array or pointer: " + identifier_);
  } catch (...) {
  }

  if (context.IsGlobalArray(identifier_)) {
    stream << "la t2, " << identifier_ << std::endl;
    stream << "add t2, t2, t1" << std::endl;
    stream << "sw t0, 0(t2)" << std::endl;
    return;
  }

  if (context.IsGlobalScalar(identifier_)) {
    throw std::runtime_error("identifier is not array or pointer: " + identifier_);
  }

  throw std::runtime_error("unknown array identifier: " + identifier_);
}

void ArrayAssignment::Print(std::ostream& stream) const {
  stream << identifier_ << "[";
  if (index_ != nullptr) {
    index_->Print(stream);
  }
  stream << "] = ";
  if (expression_ != nullptr) {
    expression_->Print(stream);
  }
  stream << ";" << std::endl;
}

}  // namespace ast
