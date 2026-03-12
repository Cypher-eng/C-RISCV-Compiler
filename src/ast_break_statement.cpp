#include "ast_break_statement.hpp"

namespace ast {

void BreakStatement::EmitRISC(std::ostream& stream, Context& context) const {
    if (context.collect_only) {
        return;
    }

    stream << "j " << context.CurrentBreakLabel() << std::endl;
}

void BreakStatement::Print(std::ostream& stream) const {
    stream << "break;" << std::endl;
}

} // namespace ast

