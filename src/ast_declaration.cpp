#include "ast_declaration.hpp"

namespace ast {

void Declaration::EmitRISC(std::ostream& stream, Context& context) const {
    bool is_float = (type_ == TypeSpecifier::FLOAT);
    int offset = context.DeclareLocal(identifier_, 4, is_float);

    if (context.collect_only) {
        if (initializer_ != nullptr) {
            initializer_->EmitRISC(stream, context);
        }
        return;
    }

    if (initializer_ != nullptr) {
        initializer_->EmitRISC(stream, context);

        if (is_float) {
            stream << "  fsw ft0, " << offset << "(s0)\n";
        } else {
            stream << "  sw t0, " << offset << "(s0)\n";
        }
    }
}

void Declaration::Print(std::ostream& stream) const {
    stream << type_ << " " << identifier_;
    if (initializer_ != nullptr) {
        stream << " = ";
        initializer_->Print(stream);
    }
    stream << ";\n";
}

} // namespace ast
