#include "ast_compound_statement.hpp"

namespace ast {

void CompoundStatement::EmitRISC(std::ostream& stream, Context& context) const {
  context.EnterScope();

  if (statements_ != nullptr) {
    statements_->EmitRISC(stream, context);
  }

  context.ExitScope();
}

void CompoundStatement::Print(std::ostream& stream) const {
  stream << "{" << std::endl;

  if (statements_ != nullptr) {
    statements_->Print(stream);
  }

  stream << "}" << std::endl;
}

}  // namespace ast
