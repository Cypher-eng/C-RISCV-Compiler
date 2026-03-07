#pragma once

#include "ast_node.hpp"

namespace ast {

class WhileStatement : public Node {
 private:
  NodePtr condition_;
  NodePtr statement_;

 public:
  WhileStatement(NodePtr condition, NodePtr statement)
      : condition_(std::move(condition)), statement_(std::move(statement)) {};

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
