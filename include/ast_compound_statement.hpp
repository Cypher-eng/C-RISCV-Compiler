#pragma once

#include "ast_node.hpp"

namespace ast {

class CompoundStatement : public Node {
 private:
  NodePtr statements_;

 public:
  CompoundStatement() : statements_(nullptr) {}

  explicit CompoundStatement(NodePtr statements)
      : statements_(std::move(statements)) {}

  const Node* GetStatements() const { return statements_.get(); }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
