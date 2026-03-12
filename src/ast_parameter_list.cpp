#include "ast_parameter_list.hpp"

namespace ast {

void ParameterList::EmitRISC(std::ostream&, Context& context) const {
    context.current_parameters = parameters_;
}

void ParameterList::Print(std::ostream& stream) const {
    for (std::size_t i = 0; i < parameters_.size(); ++i) {
        stream << "int " << parameters_[i];
        if (i + 1 < parameters_.size()) {
            stream << ", ";
        }
    }
}

} // namespace ast

