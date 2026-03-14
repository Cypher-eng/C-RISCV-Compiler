#include "ast_binary_op.hpp"

namespace ast {

void BinaryOp::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    if (left_ != nullptr) left_->EmitRISC(stream, context);
    if (right_ != nullptr) right_->EmitRISC(stream, context);
    return;
  }

  if (op_ == BinaryOpType::LogicalAnd) {
    std::string false_label = context.NewLabel();
    std::string end_label = context.NewLabel();

    left_->EmitRISC(stream, context);
    stream << "beq t0, zero, " << false_label << std::endl;

    right_->EmitRISC(stream, context);
    stream << "beq t0, zero, " << false_label << std::endl;

    stream << "li t0, 1" << std::endl;
    stream << "j " << end_label << std::endl;

    stream << false_label << ":" << std::endl;
    stream << "li t0, 0" << std::endl;

    stream << end_label << ":" << std::endl;
    return;
  }

  if (op_ == BinaryOpType::LogicalOr) {
    std::string true_label = context.NewLabel();
    std::string end_label = context.NewLabel();

    left_->EmitRISC(stream, context);
    stream << "bne t0, zero, " << true_label << std::endl;

    right_->EmitRISC(stream, context);
    stream << "bne t0, zero, " << true_label << std::endl;

    stream << "li t0, 0" << std::endl;
    stream << "j " << end_label << std::endl;

    stream << true_label << ":" << std::endl;
    stream << "li t0, 1" << std::endl;

    stream << end_label << ":" << std::endl;
    return;
  }

  left_->EmitRISC(stream, context);
  bool left_is_float = context.is_float_expr;

  stream << "  addi sp, sp, -4" << std::endl;
  if (left_is_float) {
      stream << "  fsw ft0, 0(sp)" << std::endl;
  } else {
      stream << "  sw t0, 0(sp)" << std::endl;
  }

  right_->EmitRISC(stream, context);
  bool right_is_float = context.is_float_expr;

  if (left_is_float) {
      stream << "  flw ft1, 0(sp)" << std::endl;
  } else {
      stream << "  lw t1, 0(sp)" << std::endl;
  }
  stream << "  addi sp, sp, 4" << std::endl;

  bool is_float_op = left_is_float || right_is_float;

  if (is_float_op) {
      if (!left_is_float) {
          stream << "  fcvt.s.w ft1, t1" << std::endl;
      }
      if (!right_is_float) {
          stream << "  fcvt.s.w ft0, t0" << std::endl;
      }

      switch (op_) {
          case BinaryOpType::Add:
              stream << "  fadd.s ft0, ft1, ft0" << std::endl;
              context.is_float_expr = true;
              break;
          case BinaryOpType::Sub:
              stream << "  fsub.s ft0, ft1, ft0" << std::endl;
              context.is_float_expr = true;
              break;
          case BinaryOpType::Mul:
              stream << "  fmul.s ft0, ft1, ft0" << std::endl;
              context.is_float_expr = true;
              break;
          case BinaryOpType::Div:
              stream << "  fdiv.s ft0, ft1, ft0" << std::endl;
              context.is_float_expr = true;
              break;
          case BinaryOpType::LessThan:
              stream << "  flt.s t0, ft1, ft0" << std::endl;
              context.is_float_expr = false;
              break;
          case BinaryOpType::GreaterThan:
              stream << "  flt.s t0, ft0, ft1" << std::endl;
              context.is_float_expr = false;
              break;
          case BinaryOpType::LessEqual:
              stream << "  fle.s t0, ft1, ft0" << std::endl;
              context.is_float_expr = false;
              break;
          case BinaryOpType::GreaterEqual:
              stream << "  fle.s t0, ft0, ft1" << std::endl;
              context.is_float_expr = false;
              break;
          case BinaryOpType::Equal:
              stream << "  feq.s t0, ft1, ft0" << std::endl;
              context.is_float_expr = false;
              break;
          case BinaryOpType::NotEqual:
              stream << "  feq.s t0, ft1, ft0" << std::endl;
              stream << "  xori t0, t0, 1" << std::endl;
              context.is_float_expr = false;
              break;
          default:
              break;
      }
  } else {
      switch (op_) {
          case BinaryOpType::Add:
              stream << "  add t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::Sub:
              stream << "  sub t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::Mul:
              stream << "  mul t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::Div:
              stream << "  div t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::Mod:
              stream << "  rem t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::LessThan:
              stream << "  slt t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::GreaterThan:
              stream << "  slt t0, t0, t1" << std::endl;
              break;
          case BinaryOpType::LessEqual:
              stream << "  slt t0, t0, t1" << std::endl;
              stream << "  xori t0, t0, 1" << std::endl;
              break;
          case BinaryOpType::GreaterEqual:
              stream << "  slt t0, t1, t0" << std::endl;
              stream << "  xori t0, t0, 1" << std::endl;
              break;
          case BinaryOpType::Equal:
              stream << "  sub t0, t1, t0" << std::endl;
              stream << "  seqz t0, t0" << std::endl;
              break;
          case BinaryOpType::NotEqual:
              stream << "  sub t0, t1, t0" << std::endl;
              stream << "  snez t0, t0" << std::endl;
              break;
          case BinaryOpType::BitwiseAnd:
              stream << "  and t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::BitwiseOr:
              stream << "  or t0, t1, t0" << std::endl;
              break;
          case BinaryOpType::BitwiseXor:
              stream << "  xor t0, t1, t0" << std::endl;
              break;
          default:
              break;
      }
      context.is_float_expr = false;
  }
}

void BinaryOp::Print(std::ostream& stream) const {
  stream << "(";
  left_->Print(stream);

  switch (op_) {
    case BinaryOpType::Add: stream << " + "; break;
    case BinaryOpType::Sub: stream << " - "; break;
    case BinaryOpType::Mul: stream << " * "; break;
    case BinaryOpType::Div: stream << " / "; break;
    case BinaryOpType::Mod: stream << " % "; break;
    case BinaryOpType::LessThan: stream << " < "; break;
    case BinaryOpType::GreaterThan: stream << " > "; break;
    case BinaryOpType::LessEqual: stream << " <= "; break;
    case BinaryOpType::GreaterEqual: stream << " >= "; break;
    case BinaryOpType::Equal: stream << " == "; break;
    case BinaryOpType::NotEqual: stream << " != "; break;
    case BinaryOpType::LogicalAnd: stream << " && "; break;
    case BinaryOpType::LogicalOr: stream << " || "; break;
    case BinaryOpType::BitwiseAnd: stream << " & "; break;
    case BinaryOpType::BitwiseOr: stream << " | "; break;
    case BinaryOpType::BitwiseXor: stream << " ^ "; break;
  }

  right_->Print(stream);
  stream << ")";
}

}  // namespace ast
