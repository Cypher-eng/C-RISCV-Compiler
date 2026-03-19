#pragma once

#include "ast_node.hpp"

namespace ast {

enum class BinaryOpType {
  Add,
  Sub,
  Mul,
  Div,
  Mod,

  ShiftLeft,
  ShiftRight,

  LessThan,
  GreaterThan,
  LessEqual,
  GreaterEqual,
  Equal,
  NotEqual,

  LogicalAnd,
  LogicalOr,

  BitwiseAnd,
  BitwiseOr,
  BitwiseXor
};

class BinaryOp : public Node {
 private:
  BinaryOpType op_;
  NodePtr left_;
  NodePtr right_;

 public:
  BinaryOp(BinaryOpType op, NodePtr left, NodePtr right)
      : op_(op), left_(std::move(left)), right_(std::move(right)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
