#include "ast_identifier.hpp"

namespace ast {

void Identifier::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  try {
    const auto& info = context.LookupLocalInfo(identifier_);
    if (info.kind == LocalKind::Array) {
      stream << "  addi t0, s0, " << info.offset << "\n";
      context.is_float_expr = false;
      context.is_double_expr = false;
      return;
    }

    if (info.is_double) {
        stream << "  fld ft0, " << info.offset << "(s0)\n";
        context.is_double_expr = true;
        context.is_float_expr = false;
    } else if (info.is_float) {
        stream << "  flw ft0, " << info.offset << "(s0)\n";
        context.is_float_expr = true;
        context.is_double_expr = false;
    } else {
        stream << "  lw t0, " << info.offset << "(s0)\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
    }
    return;
  } catch (...) {
  }

  if (context.IsGlobalArray(identifier_)) {
    stream << "  la t0, " << identifier_ << "\n";
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  }

  if (context.IsGlobalScalar(identifier_)) {
    stream << "  la t1, " << identifier_ << "\n";
    stream << "  lw t0, 0(t1)\n";
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  }

  throw std::runtime_error("unknown identifier: " + identifier_);
}

void Identifier::Print(std::ostream& stream) const {
  stream << identifier_;
}

}
