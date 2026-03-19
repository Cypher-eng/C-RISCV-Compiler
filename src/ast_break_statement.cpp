#include "ast_break_statement.hpp"

namespace ast {

void BreakStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  if (context.HasLoop()) {
    stream << "j " << context.CurrentBreakLabel() << std::endl;
    return;
  }

  if (context.HasSwitch()) {
    stream << "j " << context.CurrentSwitchBreakLabel() << std::endl;
    return;
  }
}

void BreakStatement::Print(std::ostream& stream) const {
  stream << "break;" << std::endl;
}

}  // namespace ast
