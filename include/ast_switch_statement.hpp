#pragma once

#include "ast_case_statement.hpp"
#include "ast_compound_statement.hpp"
#include "ast_default_statement.hpp"
#include "ast_node.hpp"

namespace ast {

class SwitchStatement : public Node {
 private:
  NodePtr expression_;
  NodePtr body_;

 public:
  SwitchStatement(NodePtr expression, NodePtr body)
      : expression_(std::move(expression)), body_(std::move(body)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
