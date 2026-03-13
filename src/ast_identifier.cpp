#include "ast_identifier.hpp"

namespace ast {

void Identifier::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  try {
    int offset = context.LookupLocal(identifier_);
    stream << "lw t0, " << offset << "(s0)" << std::endl;
    return;
  } catch (...) {
  }

  if (context.IsGlobal(identifier_)) {
    stream << "la t1, " << identifier_ << std::endl;
    stream << "lw t0, 0(t1)" << std::endl;
    return;
  }

  throw std::runtime_error("unknown identifier: " + identifier_);
}

void Identifier::Print(std::ostream& stream) const {
  stream << identifier_;
}

}  // namespace ast


