#pragma once

#include "ast_node.hpp"

namespace ast {

class ArrayAssignment : public Node {
 private:
  std::string identifier_;
  NodePtr index_;
  NodePtr expression_;

 public:
  ArrayAssignment(std::string identifier, NodePtr index, NodePtr expression)
      : identifier_(std::move(identifier)),
        index_(std::move(index)),
        expression_(std::move(expression)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast

