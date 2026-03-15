#include "ast_function_definition.hpp"

#include <sstream>
#include <stdexcept>

#include "ast_direct_declarator.hpp"
#include "ast_identifier.hpp"
#include "ast_parameter_list.hpp"

namespace ast {

void FunctionDefinition::EmitRISC(std::ostream& stream,
                                  Context& context) const {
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
      if (param.is_pointer) {
        context.DeclarePointer(param.name);
      } else {
        bool is_float = (param.type == TypeSpecifier::FLOAT);
        bool is_double = (param.type == TypeSpecifier::DOUBLE);
        int bytes = is_double ? 8 : 4;
        context.DeclareLocal(param.name, bytes, is_float, is_double);
      }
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

  stream << ".text\n";
  stream << ".globl " << function_name << "\n";
  stream << function_name << ":\n";

  stream << "  addi sp, sp, -" << frame_size << "\n";
  stream << "  sw ra, " << frame_size - 4 << "(sp)\n";
  stream << "  sw s0, " << frame_size - 8 << "(sp)\n";
  stream << "  addi s0, sp, " << frame_size << "\n";

  context.ResetFunction();
  context.current_function_name = function_name;
  context.collect_only = false;

  if (parameters_ != nullptr) {
    parameters_->EmitRISC(dummy, context);
    context.EnterScope();

    static const char* arg_regs[] = {"a0", "a1", "a2", "a3",
                                     "a4", "a5", "a6", "a7"};
    static const char* farg_regs[] = {"fa0", "fa1", "fa2", "fa3",
                                      "fa4", "fa5", "fa6", "fa7"};

    int int_reg_idx = 0;
    int float_reg_idx = 0;

    for (std::size_t i = 0; i < context.current_parameters.size(); ++i) {
      const auto& param = context.current_parameters[i];

      if (param.is_pointer) {
        if (int_reg_idx >= 8) throw std::runtime_error("error");
        int offset = context.DeclarePointer(param.name);
        stream << "  sw " << arg_regs[int_reg_idx++] << ", " << offset
               << "(s0)\n";
        continue;
      }

      bool is_float = (param.type == TypeSpecifier::FLOAT);
      bool is_double = (param.type == TypeSpecifier::DOUBLE);
      int bytes = is_double ? 8 : 4;
      int offset = context.DeclareLocal(param.name, bytes, is_float, is_double);

      if (is_double) {
        if (float_reg_idx >= 8) throw std::runtime_error("error");
        stream << "  fsd " << farg_regs[float_reg_idx++] << ", " << offset
               << "(s0)\n";
      } else if (is_float) {
        if (float_reg_idx >= 8) throw std::runtime_error("error");
        stream << "  fsw " << farg_regs[float_reg_idx++] << ", " << offset
               << "(s0)\n";
      } else {
        if (int_reg_idx >= 8) throw std::runtime_error("error");
        stream << "  sw " << arg_regs[int_reg_idx++] << ", " << offset
               << "(s0)\n";
      }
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

  stream << ".Lreturn_" << function_name << ":\n";
  stream << "  lw ra, " << frame_size - 4 << "(sp)\n";
  stream << "  lw s0, " << frame_size - 8 << "(sp)\n";
  stream << "  addi sp, sp, " << frame_size << "\n";
  stream << "  ret\n";
}

void FunctionDefinition::Print(std::ostream& stream) const {
  stream << declaration_specifiers_ << " ";
  declarator_->Print(stream);
  stream << "(";

  if (parameters_ != nullptr) {
    parameters_->Print(stream);
  }

  stream << ") {\n";

  if (compound_statement_ != nullptr) {
    compound_statement_->Print(stream);
  }

  stream << "}\n";
}

}  // namespace ast
