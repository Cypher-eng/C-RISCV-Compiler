#include "ast_argument_list.hpp"

namespace ast {

void ArgumentList::EmitRISC(std::ostream& stream, Context& context) const {
    for (const auto& arg : arguments_) {
        if (arg != nullptr) {
            arg->EmitRISC(stream, context);
        }
    }
}

void ArgumentList::Print(std::ostream& stream) const {
    for (std::size_t i = 0; i < arguments_.size(); ++i) {
        arguments_[i]->Print(stream);
        if (i + 1 < arguments_.size()) {
            stream << ", ";
        }
    }
}

} // namespace ast

