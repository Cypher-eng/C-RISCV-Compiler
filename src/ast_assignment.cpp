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
      const auto& info = context.LookupLocalInfo(identifier_);

      if (info.is_float) {
        if (!context.is_float_expr) {
          stream << "  fcvt.s.w ft0, t0\n";
        }
        stream << "  fsw ft0, " << info.offset << "(s0)\n";
        context.is_float_expr = true;
      } else {
        if (context.is_float_expr) {
          stream << "  fcvt.w.s t0, ft0, rtz\n";
        }
        stream << "  sw t0, " << info.offset << "(s0)\n";
        context.is_float_expr = false;
      }
      return;
    } catch (...) {
    }

    if (context.IsGlobal(identifier_)) {
      stream << "  la t1, " << identifier_ << "\n";
      stream << "  sw t0, 0(t1)\n";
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
  stream << ";\n";
}

}
