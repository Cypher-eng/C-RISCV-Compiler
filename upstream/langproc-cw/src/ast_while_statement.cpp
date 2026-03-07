#include "ast_while_statement.hpp"

namespace ast {

void WhileStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (condition_ != nullptr) {
      condition_->EmitRISC(stream, context);
    }
    if (statement_ != nullptr) {
      statement_->EmitRISC(stream, context);
    }
    return;
  }

  std::string cond_label = context.NewLabel();
  std::string end_label = context.NewLabel();

  context.EnterLoop(end_label, cond_label);

  stream << cond_label << ":" << std::endl;
  condition_->EmitRISC(stream, context);
  stream << "beq t0, zero, " << end_label << std::endl;

  if (statement_ != nullptr) {
    statement_->EmitRISC(stream, context);
  }

  stream << "j " << cond_label << std::endl;
  stream << end_label << ":" << std::endl;

  context.ExitLoop();
}

void WhileStatement::Print(std::ostream& stream) const {
  stream << "while (";
  condition_->Print(stream);
  stream << ") ";

  if (statement_ != nullptr) {
    statement_->Print(stream);
  }
}

}  // namespace ast
