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
    const auto& info = context.LookupLocalInfo(identifier_);
    if (info.kind == LocalKind::Array) {
      stream << "addi t1, s0, " << info.offset << std::endl;
      stream << "add t1, t1, t0" << std::endl;
      stream << "lw t0, 0(t1)" << std::endl;
      return;
    }
    if (info.kind == LocalKind::Pointer) {
      stream << "mv t1, t0" << std::endl;
      stream << "lw t0, " << info.offset << "(s0)" << std::endl;
      stream << "add t0, t0, t1" << std::endl;
      stream << "lw t0, 0(t0)" << std::endl;
      return;
    }
    throw std::runtime_error("identifier is not array or pointer: " + identifier_);
  } catch (...) {
  }

  if (context.IsGlobalArray(identifier_)) {
    stream << "la t1, " << identifier_ << std::endl;
    stream << "add t1, t1, t0" << std::endl;
    stream << "lw t0, 0(t1)" << std::endl;
    return;
  }

  if (context.IsGlobalScalar(identifier_)) {
    throw std::runtime_error("identifier is not array or pointer: " + identifier_);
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
