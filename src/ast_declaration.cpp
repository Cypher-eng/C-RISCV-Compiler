#include "ast_declaration.hpp"

namespace ast {

void Declaration::EmitRISC(std::ostream& stream, Context& context) const {
  int bytes = 4;
  bool is_float = false;
  bool is_double = false;

  switch (type_) {
    case TypeSpecifier::CHAR:
      bytes = 1;
      break;
    case TypeSpecifier::INT:
      bytes = 4;
      break;
    case TypeSpecifier::FLOAT:
      bytes = 4;
      is_float = true;
      break;
    case TypeSpecifier::DOUBLE:
      bytes = 8;
      is_double = true;
      break;
    case TypeSpecifier::VOID:
      bytes = 1;
      break;
  }

  int offset;
  if (is_pointer_) {
    offset = context.DeclarePointer(identifier_);
  } else {
    offset = context.DeclareLocal(identifier_, bytes, is_float, is_double);
  }

  if (context.collect_only) {
    if (initializer_ != nullptr) {
      initializer_->EmitRISC(stream, context);
    }
    return;
  }

  if (initializer_ != nullptr) {
    initializer_->EmitRISC(stream, context);

    if (is_pointer_) {
      stream << "  sw t0, " << offset << "(s0)\n";
      context.is_float_expr = false;
      context.is_double_expr = false;
    } else if (is_double) {
      stream << "  fsd ft0, " << offset << "(s0)\n";
    } else if (is_float) {
      stream << "  fsw ft0, " << offset << "(s0)\n";
    } else if (bytes == 1) {
      stream << "  sb t0, " << offset << "(s0)\n";
      context.is_float_expr = false;
      context.is_double_expr = false;
    } else {
      stream << "  sw t0, " << offset << "(s0)\n";
      context.is_float_expr = false;
      context.is_double_expr = false;
    }
  }
}

void Declaration::Print(std::ostream& stream) const {
  stream << type_ << " ";
  if (is_pointer_) {
    stream << "*";
  }
  stream << identifier_;
  if (initializer_ != nullptr) {
    stream << " = ";
    initializer_->Print(stream);
  }
  stream << ";\n";
}

}  // namespace ast
