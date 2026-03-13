#include "ast_array_access.hpp"

namespace ast {

void ArrayAccess::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (index_ != nullptr) {
      index_->EmitRISC(stream, context);
    }
    return;
  }

  index_->EmitRISC(stream, context);
  stream << "slli t0, t0, 2" << std::endl;

  try {
    int base_offset = context.LookupLocal(identifier_);
    stream << "addi t1, s0, " << base_offset << std::endl;
    stream << "add t1, t1, t0" << std::endl;
    stream << "lw t0, 0(t1)" << std::endl;
    return;
  } catch (...) {
  }

  if (context.IsGlobal(identifier_)) {
    stream << "la t1, " << identifier_ << std::endl;
    stream << "add t1, t1, t0" << std::endl;
    stream << "lw t0, 0(t1)" << std::endl;
    return;
  }

  throw std::runtime_error("unknown array identifier: " + identifier_);
}

void ArrayAccess::Print(std::ostream& stream) const {
  stream << identifier_ << "[";
  if (index_ != nullptr) {
    index_->Print(stream);
  }
  stream << "]";
}

}  // namespace ast
