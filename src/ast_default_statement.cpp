#include "ast_default_statement.hpp"

namespace ast {

void DefaultStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (statement_ != nullptr) {
    statement_->EmitRISC(stream, context);
  }
}

void DefaultStatement::Print(std::ostream& stream) const {
  stream << "default:" << std::endl;
  if (statement_ != nullptr) {
    statement_->Print(stream);
  }
}

}  // namespace ast
