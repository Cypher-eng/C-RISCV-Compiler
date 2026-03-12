#include "ast_for_statement.hpp"

namespace ast {

void ForStatement::EmitRISC(std::ostream& stream, Context& context) const {
    if (context.collect_only) {
        if (init_ != nullptr) {
            init_->EmitRISC(stream, context);
        }
        if (condition_ != nullptr) {
            condition_->EmitRISC(stream, context);
        }
        if (update_ != nullptr) {
            update_->EmitRISC(stream, context);
        }
        if (statement_ != nullptr) {
            statement_->EmitRISC(stream, context);
        }
        return;
    }

    std::string cond_label = context.NewLabel();
    std::string update_label = context.NewLabel();
    std::string end_label = context.NewLabel();

    if (init_ != nullptr) {
        init_->EmitRISC(stream, context);
    }

    context.EnterLoop(end_label, update_label);

    stream << cond_label << ":" << std::endl;

    if (condition_ != nullptr) {
        condition_->EmitRISC(stream, context);
        stream << "beq t0, zero, " << end_label << std::endl;
    }

    if (statement_ != nullptr) {
        statement_->EmitRISC(stream, context);
    }

    stream << update_label << ":" << std::endl;

    if (update_ != nullptr) {
        update_->EmitRISC(stream, context);
    }

    stream << "j " << cond_label << std::endl;
    stream << end_label << ":" << std::endl;

    context.ExitLoop();
}

void ForStatement::Print(std::ostream& stream) const {
    stream << "for (";

    if (init_ != nullptr) {
        init_->Print(stream);
    } else {
        stream << ";";
    }

    stream << " ";

    if (condition_ != nullptr) {
        condition_->Print(stream);
    }
    stream << "; ";

    if (update_ != nullptr) {
        update_->Print(stream);
    }

    stream << ") ";

    if (statement_ != nullptr) {
        statement_->Print(stream);
    }
}

} // namespace ast

