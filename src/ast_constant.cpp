#include "ast_constant.hpp"

namespace ast {

void IntConstant::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }
  stream << "li t0, " << value_ << std::endl;
}

void IntConstant::Print(std::ostream& stream) const {
  stream << value_;
}

}  // namespace ast
