#pragma once

#include "ast_node.hpp"

namespace ast {

class Assignment : public Node {
 private:
  std::string identifier_;
  NodePtr expression_;

 public:
  Assignment(std::string identifier, NodePtr expression)
      : identifier_(std::move(identifier)),
        expression_(std::move(expression)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
