#include "ast_function_definition.hpp"
#include "ast_direct_declarator.hpp"
#include "ast_identifier.hpp"
#include "ast_parameter_list.hpp"

#include <sstream>
#include <stdexcept>

namespace ast {

void FunctionDefinition::EmitRISC(std::ostream& stream, Context& context) const {
    std::ostringstream name_stream;
    declarator_->Print(name_stream);
    std::string function_name = name_stream.str();

    if (function_name.size() >= 2 &&
        function_name.substr(function_name.size() - 2) == "()") {
        function_name = function_name.substr(0, function_name.size() - 2);
    }

    std::ostringstream dummy;

    context.ResetFunction();
    context.current_function_name = function_name;
    context.collect_only = true;

    if (parameters_ != nullptr) {
        parameters_->EmitRISC(dummy, context);
        context.EnterScope();
        for (const auto& param : context.current_parameters) {
            context.DeclareLocal(param);
        }
        if (compound_statement_ != nullptr) {
            compound_statement_->EmitRISC(dummy, context);
        }
        context.ExitScope();
    } else {
        if (compound_statement_ != nullptr) {
            compound_statement_->EmitRISC(dummy, context);
        }
    }

    int local_stack_size = context.GetAlignedStackSize();
    int frame_size = local_stack_size + 16;

    stream << ".text" << std::endl;
    stream << ".globl " << function_name << std::endl;
    stream << function_name << ":" << std::endl;

    stream << "addi sp, sp, -" << frame_size << std::endl;
    stream << "sw ra, " << frame_size - 4 << "(sp)" << std::endl;
    stream << "sw s0, " << frame_size - 8 << "(sp)" << std::endl;
    stream << "addi s0, sp, " << frame_size << std::endl;

    context.ResetFunction();
    context.current_function_name = function_name;
    context.collect_only = false;

    if (parameters_ != nullptr) {
        parameters_->EmitRISC(dummy, context);
        context.EnterScope();

        static const char* arg_regs[] = {"a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7"};
        for (std::size_t i = 0; i < context.current_parameters.size(); ++i) {
            if (i >= 8) {
                throw std::runtime_error("More than 8 parameters not supported");
            }
            int offset = context.DeclareLocal(context.current_parameters[i]);
            stream << "sw " << arg_regs[i] << ", " << offset << "(s0)" << std::endl;
        }

        if (compound_statement_ != nullptr) {
            compound_statement_->EmitRISC(stream, context);
        }

        context.ExitScope();
    } else {
        if (compound_statement_ != nullptr) {
            compound_statement_->EmitRISC(stream, context);
        }
    }

    stream << ".Lreturn_" << function_name << ":" << std::endl;
    stream << "lw ra, " << frame_size - 4 << "(sp)" << std::endl;
    stream << "lw s0, " << frame_size - 8 << "(sp)" << std::endl;
    stream << "addi sp, sp, " << frame_size << std::endl;
    stream << "ret" << std::endl;
}

void FunctionDefinition::Print(std::ostream& stream) const {
    stream << declaration_specifiers_ << " ";
    declarator_->Print(stream);
    stream << "(";

    if (parameters_ != nullptr) {
        parameters_->Print(stream);
    }

    stream << ") {" << std::endl;

    if (compound_statement_ != nullptr) {
        compound_statement_->Print(stream);
    }

    stream << "}" << std::endl;
}

} // namespace ast

