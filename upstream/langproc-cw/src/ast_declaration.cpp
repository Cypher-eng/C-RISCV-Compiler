#include "ast_declaration.hpp"

namespace ast {

void Declaration::EmitRISC(std::ostream& stream, Context& context) const {
  int offset = context.DeclareLocal(identifier_);

  if (initial_value_ != nullptr) {
    initial_value_->EmitRISC(stream, context);

    stream << "    sw t0, " << offset << "(s0)" << std::endl;
  }
}

void Declaration::Print(std::ostream& stream) const {
  stream << "int " << identifier_;

  if (initial_value_ != nullptr) {
    stream << " = ";
    initial_value_->Print(stream);
  }

  stream << ";" << std::endl;
}

}  // namespace ast
