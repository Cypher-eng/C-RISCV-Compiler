#include "ast_declaration.hpp"

namespace ast {

void Declaration::EmitRISC(std::ostream& stream, Context& context) const {
    int offset = context.DeclareLocal(identifier_);

    if (context.collect_only) {
        if (initializer_ != nullptr) {
            initializer_->EmitRISC(stream, context);
        }
        return;
    }

    if (initializer_ != nullptr) {
        initializer_->EmitRISC(stream, context);
        stream << "sw t0, " << offset << "(s0)" << std::endl;
    }
}

void Declaration::Print(std::ostream& stream) const {
    stream << "int " << identifier_;
    if (initializer_ != nullptr) {
        stream << " = ";
        initializer_->Print(stream);
    }
    stream << ";" << std::endl;
}

} // namespace ast


