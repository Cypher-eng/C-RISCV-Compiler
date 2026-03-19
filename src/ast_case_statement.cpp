#include "ast_case_statement.hpp"

namespace ast {

void CaseStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (statement_ != nullptr) {
    statement_->EmitRISC(stream, context);
  }
}

void CaseStatement::Print(std::ostream& stream) const {
  stream << "case " << value_ << ":" << std::endl;
  if (statement_ != nullptr) {
    statement_->Print(stream);
  }
}

}  // namespace ast
