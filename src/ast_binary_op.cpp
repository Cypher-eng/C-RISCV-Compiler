#include "ast_binary_op.hpp"

#include "ast_identifier.hpp"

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
    stream << "  beq t0, zero, " << false_label << "\n";
    right_->EmitRISC(stream, context);
    stream << "  beq t0, zero, " << false_label << "\n";
    stream << "  li t0, 1\n";
    stream << "  j " << end_label << "\n";
    stream << false_label << ":\n";
    stream << "  li t0, 0\n";
    stream << end_label << ":\n";
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  }

  if (op_ == BinaryOpType::LogicalOr) {
    std::string true_label = context.NewLabel();
    std::string end_label = context.NewLabel();
    left_->EmitRISC(stream, context);
    stream << "  bne t0, zero, " << true_label << "\n";
    right_->EmitRISC(stream, context);
    stream << "  bne t0, zero, " << true_label << "\n";
    stream << "  li t0, 0\n";
    stream << "  j " << end_label << "\n";
    stream << true_label << ":\n";
    stream << "  li t0, 1\n";
    stream << end_label << ":\n";
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  }

  left_->EmitRISC(stream, context);
  bool left_is_float = context.is_float_expr;
  bool left_is_double = context.is_double_expr;

  if (left_is_double) {
    stream << "  addi sp, sp, -8\n";
    stream << "  fsd ft0, 0(sp)\n";
  } else {
    stream << "  addi sp, sp, -4\n";
    if (left_is_float) {
      stream << "  fsw ft0, 0(sp)\n";
    } else {
      stream << "  sw t0, 0(sp)\n";
    }
  }

  right_->EmitRISC(stream, context);
  bool right_is_float = context.is_float_expr;
  bool right_is_double = context.is_double_expr;

  if (left_is_double) {
    stream << "  fld ft1, 0(sp)\n";
    stream << "  addi sp, sp, 8\n";
  } else {
    if (left_is_float) {
      stream << "  flw ft1, 0(sp)\n";
    } else {
      stream << "  lw t1, 0(sp)\n";
    }
    stream << "  addi sp, sp, 4\n";
  }

  bool is_double_op = left_is_double || right_is_double;
  bool is_float_op = (!is_double_op) && (left_is_float || right_is_float);

  if (is_double_op) {
    if (!left_is_double) {
      if (left_is_float)
        stream << "  fcvt.d.s ft1, ft1\n";
      else
        stream << "  fcvt.d.w ft1, t1\n";
    }
    if (!right_is_double) {
      if (right_is_float)
        stream << "  fcvt.d.s ft0, ft0\n";
      else
        stream << "  fcvt.d.w ft0, t0\n";
    }
    switch (op_) {
      case BinaryOpType::Add:
        stream << "  fadd.d ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Sub:
        stream << "  fsub.d ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Mul:
        stream << "  fmul.d ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Div:
        stream << "  fdiv.d ft0, ft1, ft0\n";
        break;
      default:
        break;
    }
    context.is_double_expr = true;
    context.is_float_expr = false;
  } else if (is_float_op) {
    if (!left_is_float) stream << "  fcvt.s.w ft1, t1\n";
    if (!right_is_float) stream << "  fcvt.s.w ft0, t0\n";
    switch (op_) {
      case BinaryOpType::Add:
        stream << "  fadd.s ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Sub:
        stream << "  fsub.s ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Mul:
        stream << "  fmul.s ft0, ft1, ft0\n";
        break;
      case BinaryOpType::Div:
        stream << "  fdiv.s ft0, ft1, ft0\n";
        break;
      case BinaryOpType::LessThan:
        stream << "  flt.s t0, ft1, ft0\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      case BinaryOpType::GreaterThan:
        stream << "  flt.s t0, ft0, ft1\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      case BinaryOpType::LessEqual:
        stream << "  fle.s t0, ft1, ft0\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      case BinaryOpType::GreaterEqual:
        stream << "  fle.s t0, ft0, ft1\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      case BinaryOpType::Equal:
        stream << "  feq.s t0, ft1, ft0\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      case BinaryOpType::NotEqual:
        stream << "  feq.s t0, ft1, ft0\n  xori t0, t0, 1\n";
        context.is_float_expr = false;
        context.is_double_expr = false;
        return;
      default:
        break;
    }
    context.is_float_expr = true;
    context.is_double_expr = false;
  } else {
    bool left_is_pointer = false;
    if (auto* left_id = dynamic_cast<const Identifier*>(left_.get())) {
      try {
        left_is_pointer = context.IsLocalPointer(left_id->GetName());
      } catch (...) {
        left_is_pointer = false;
      }
    }

    if (left_is_pointer &&
        (op_ == BinaryOpType::Add || op_ == BinaryOpType::Sub)) {
      stream << "  slli t0, t0, 2\n";
    }

    switch (op_) {
      case BinaryOpType::Add:
        stream << "  add t0, t1, t0\n";
        break;
      case BinaryOpType::Sub:
        stream << "  sub t0, t1, t0\n";
        break;
      case BinaryOpType::Mul:
        stream << "  mul t0, t1, t0\n";
        break;
      case BinaryOpType::Div:
        stream << "  div t0, t1, t0\n";
        break;
      case BinaryOpType::Mod:
        stream << "  rem t0, t1, t0\n";
        break;
      case BinaryOpType::ShiftLeft:
        stream << "  sll t0, t1, t0\n";
        break;
      case BinaryOpType::ShiftRight:
        stream << "  sra t0, t1, t0\n";
        break;
      case BinaryOpType::LessThan:
        stream << "  slt t0, t1, t0\n";
        break;
      case BinaryOpType::GreaterThan:
        stream << "  slt t0, t0, t1\n";
        break;
      case BinaryOpType::LessEqual:
        stream << "  slt t0, t0, t1\n  xori t0, t0, 1\n";
        break;
      case BinaryOpType::GreaterEqual:
        stream << "  slt t0, t1, t0\n  xori t0, t0, 1\n";
        break;
      case BinaryOpType::Equal:
        stream << "  sub t0, t1, t0\n  seqz t0, t0\n";
        break;
      case BinaryOpType::NotEqual:
        stream << "  sub t0, t1, t0\n  snez t0, t0\n";
        break;
      case BinaryOpType::BitwiseAnd:
        stream << "  and t0, t1, t0\n";
        break;
      case BinaryOpType::BitwiseOr:
        stream << "  or t0, t1, t0\n";
        break;
      case BinaryOpType::BitwiseXor:
        stream << "  xor t0, t1, t0\n";
        break;
      default:
        break;
    }
    context.is_float_expr = false;
    context.is_double_expr = false;
  }
}

void BinaryOp::Print(std::ostream& stream) const {
  stream << "(";
  left_->Print(stream);

  switch (op_) {
    case BinaryOpType::Add:
      stream << " + ";
      break;
    case BinaryOpType::Sub:
      stream << " - ";
      break;
    case BinaryOpType::Mul:
      stream << " * ";
      break;
    case BinaryOpType::Div:
      stream << " / ";
      break;
    case BinaryOpType::Mod:
      stream << " % ";
      break;
    case BinaryOpType::ShiftLeft:
      stream << " << ";
      break;
    case BinaryOpType::ShiftRight:
      stream << " >> ";
      break;
    case BinaryOpType::LessThan:
      stream << " < ";
      break;
    case BinaryOpType::GreaterThan:
      stream << " > ";
      break;
    case BinaryOpType::LessEqual:
      stream << " <= ";
      break;
    case BinaryOpType::GreaterEqual:
      stream << " >= ";
      break;
    case BinaryOpType::Equal:
      stream << " == ";
      break;
    case BinaryOpType::NotEqual:
      stream << " != ";
      break;
    case BinaryOpType::LogicalAnd:
      stream << " && ";
      break;
    case BinaryOpType::LogicalOr:
      stream << " || ";
      break;
    case BinaryOpType::BitwiseAnd:
      stream << " & ";
      break;
    case BinaryOpType::BitwiseOr:
      stream << " | ";
      break;
    case BinaryOpType::BitwiseXor:
      stream << " ^ ";
      break;
  }

  right_->Print(stream);
  stream << ")";
}

}  // namespace ast
