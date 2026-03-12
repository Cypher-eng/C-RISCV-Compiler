#include "ast_continue_statement.hpp"

namespace ast {

void ContinueStatement::EmitRISC(std::ostream& stream, Context& context) const {
    if (context.collect_only) {
        return;
    }

    stream << "j " << context.CurrentContinueLabel() << std::endl;
}

void ContinueStatement::Print(std::ostream& stream) const {
    stream << "continue;" << std::endl;
}

} // namespace ast
