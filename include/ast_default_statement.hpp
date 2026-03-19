#pragma once

#include "ast_node.hpp"

namespace ast {

class DefaultStatement : public Node {
 private:
  NodePtr statement_;

 public:
  explicit DefaultStatement(NodePtr statement)
      : statement_(std::move(statement)) {}

  const Node* GetStatement() const { return statement_.get(); }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
