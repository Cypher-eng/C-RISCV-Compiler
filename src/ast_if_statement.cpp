#include "ast_if_statement.hpp"

namespace ast {

void IfStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (condition_ != nullptr) {
      condition_->EmitRISC(stream, context);
    }
    if (then_statement_ != nullptr) {
      then_statement_->EmitRISC(stream, context);
    }
    if (else_statement_ != nullptr) {
      else_statement_->EmitRISC(stream, context);
    }
    return;
  }

  std::string else_label = context.NewLabel();
  std::string end_label = context.NewLabel();

  condition_->EmitRISC(stream, context);
  stream << "beq t0, zero, " << else_label << std::endl;

  if (then_statement_ != nullptr) {
    then_statement_->EmitRISC(stream, context);
  }

  stream << "j " << end_label << std::endl;
  stream << else_label << ":" << std::endl;

  if (else_statement_ != nullptr) {
    else_statement_->EmitRISC(stream, context);
  }

  stream << end_label << ":" << std::endl;
}

void IfStatement::Print(std::ostream& stream) const {
  stream << "if (";
  condition_->Print(stream);
  stream << ") ";

  if (then_statement_ != nullptr) {
    then_statement_->Print(stream);
  }

  if (else_statement_ != nullptr) {
    stream << "else ";
    else_statement_->Print(stream);
  }
}

}  // namespace ast
