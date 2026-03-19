#include "ast_switch_statement.hpp"

#include <vector>

namespace ast {

void SwitchStatement::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (expression_ != nullptr) expression_->EmitRISC(stream, context);
    if (body_ != nullptr) body_->EmitRISC(stream, context);
    return;
  }

  expression_->EmitRISC(stream, context);
  stream << "  mv t2, t0\n";

  std::string switch_end = context.NewLabel();
  std::string default_label = switch_end;

  const auto* compound = dynamic_cast<const CompoundStatement*>(body_.get());
  if (compound == nullptr) {
    context.EnterSwitch(switch_end);
    body_->EmitRISC(stream, context);
    context.ExitSwitch();
    stream << switch_end << ":\n";
    return;
  }

  const auto* list = dynamic_cast<const NodeList*>(compound->GetStatements());
  if (list == nullptr) {
    context.EnterSwitch(switch_end);
    body_->EmitRISC(stream, context);
    context.ExitSwitch();
    stream << switch_end << ":\n";
    return;
  }

  struct CaseInfo {
    const CaseStatement* node;
    std::string label;
  };

  std::vector<CaseInfo> cases;
  const DefaultStatement* default_stmt = nullptr;

  for (const auto& item : list->GetNodes()) {
    if (const auto* case_stmt =
            dynamic_cast<const CaseStatement*>(item.get())) {
      cases.push_back({case_stmt, context.NewLabel()});
    } else if (const auto* def_stmt =
                   dynamic_cast<const DefaultStatement*>(item.get())) {
      default_stmt = def_stmt;
      default_label = context.NewLabel();
    }
  }

  for (const auto& c : cases) {
    stream << "  li t1, " << c.node->GetValue() << "\n";
    stream << "  beq t2, t1, " << c.label << "\n";
  }

  if (default_stmt != nullptr) {
    stream << "  j " << default_label << "\n";
  } else {
    stream << "  j " << switch_end << "\n";
  }

  context.EnterSwitch(switch_end);

  for (const auto& item : list->GetNodes()) {
    if (const auto* case_stmt =
            dynamic_cast<const CaseStatement*>(item.get())) {
      for (const auto& c : cases) {
        if (c.node == case_stmt) {
          stream << c.label << ":\n";
          if (case_stmt->GetStatement() != nullptr) {
            case_stmt->GetStatement()->EmitRISC(stream, context);
          }
          break;
        }
      }
      continue;
    }

    if (const auto* def_stmt =
            dynamic_cast<const DefaultStatement*>(item.get())) {
      stream << default_label << ":\n";
      if (def_stmt->GetStatement() != nullptr) {
        def_stmt->GetStatement()->EmitRISC(stream, context);
      }
      continue;
    }

    item->EmitRISC(stream, context);
  }

  context.ExitSwitch();
  stream << switch_end << ":\n";
}

void SwitchStatement::Print(std::ostream& stream) const {
  stream << "switch(";
  if (expression_ != nullptr) {
    expression_->Print(stream);
  }
  stream << ")" << std::endl;
  if (body_ != nullptr) {
    body_->Print(stream);
  }
}

}  // namespace ast
