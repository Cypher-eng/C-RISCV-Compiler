#include "ast_identifier.hpp"

namespace ast {

void Identifier::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  int offset = context.LookupLocal(identifier_);
  stream << "lw t0, " << offset << "(s0)" << std::endl;
}

void Identifier::Print(std::ostream& stream) const { stream << identifier_; }

}  // namespace ast
