#include "ast_function_call.hpp"
#include "ast_argument_list.hpp"

#include <stdexcept>

namespace ast {

void FunctionCall::EmitRISC(std::ostream& stream, Context& context) const {
    if (context.collect_only) {
        if (arguments_ != nullptr) {
            arguments_->EmitRISC(stream, context);
        }
        return;
    }

    static const char* arg_regs[] = {"a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7"};

    if (arguments_ != nullptr) {
        const auto* arg_list = dynamic_cast<const ArgumentList*>(arguments_.get());
        if (arg_list == nullptr) {
            throw std::runtime_error("FunctionCall: arguments_ is not an ArgumentList");
        }

        const auto& args = arg_list->GetArguments();
        if (args.size() > 8) {
            throw std::runtime_error("More than 8 arguments not supported");
        }

        for (std::size_t i = args.size(); i > 0; --i) {
            args[i - 1]->EmitRISC(stream, context);
            stream << "addi sp, sp, -4" << std::endl;
            stream << "sw t0, 0(sp)" << std::endl;
        }

        for (std::size_t i = 0; i < args.size(); ++i) {
            stream << "lw " << arg_regs[i] << ", 0(sp)" << std::endl;
            stream << "addi sp, sp, 4" << std::endl;
        }
    }

    stream << "call " << function_name_ << std::endl;
    stream << "mv t0, a0" << std::endl;
}

void FunctionCall::Print(std::ostream& stream) const {
    stream << function_name_ << "(";
    if (arguments_ != nullptr) {
        arguments_->Print(stream);
    }
    stream << ")";
}

} // namespace ast

