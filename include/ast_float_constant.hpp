#pragma once

#include "ast_node.hpp"
#include <cstring>
#include <cstdint>

namespace ast {

class FloatConstant : public Node {
 private:
  double value_;

 public:
  FloatConstant(double value) : value_(value) {}

  void EmitRISC(std::ostream& stream, Context& context) const override {
      if (context.collect_only) {
          return;
      }


      float f_val = static_cast<float>(value_);

      //  IEEE-754
      uint32_t bits;
      std::memcpy(&bits, &f_val, sizeof(float));

      stream << "  li t0, " << bits << "  # add float" << std::endl;

      stream << "  fmv.w.x ft0, t0" << std::endl;
      context.is_float_expr = true;
  }

  void Print(std::ostream& stream) const override {
      stream << value_;
  }
};

}  // namespace ast
