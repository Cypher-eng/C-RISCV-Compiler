#include "ast_function_definition.hpp"

#include <sstream>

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

  context.ResetFunction();
  context.current_function_name = function_name;
  context.collect_only = true;

  std::ostringstream dummy_stream;
  context.EnterScope();
  if (compound_statement_ != nullptr) {
    compound_statement_->EmitRISC(dummy_stream, context);
  }
  context.ExitScope();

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

  context.EnterScope();
  if (compound_statement_ != nullptr) {
    compound_statement_->EmitRISC(stream, context);
  }
  context.ExitScope();

  stream << ".Lreturn_" << function_name << ":" << std::endl;
  stream << "lw ra, " << frame_size - 4 << "(sp)" << std::endl;
  stream << "lw s0, " << frame_size - 8 << "(sp)" << std::endl;
  stream << "addi sp, sp, " << frame_size << std::endl;
  stream << "ret" << std::endl;
}

void FunctionDefinition::Print(std::ostream& stream) const {
  stream << declaration_specifiers_ << " ";

  declarator_->Print(stream);
  stream << "(){" << std::endl;

  if (compound_statement_ != nullptr) {
    compound_statement_->Print(stream);
  }

  stream << "}" << std::endl;
}

}  // namespace ast
