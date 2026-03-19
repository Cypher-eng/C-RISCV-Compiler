#pragma once

#include "ast_node.hpp"

namespace ast {

class CaseStatement : public Node {
 private:
  int value_;
  NodePtr statement_;

 public:
  CaseStatement(int value, NodePtr statement)
      : value_(value), statement_(std::move(statement)) {}

  int GetValue() const { return value_; }
  const Node* GetStatement() const { return statement_.get(); }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
