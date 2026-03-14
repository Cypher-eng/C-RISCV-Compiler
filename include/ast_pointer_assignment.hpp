#pragma once

#include "ast_node.hpp"

namespace ast {

class PointerAssignment : public Node {
 private:
  std::string pointer_name_;
  NodePtr expression_;

 public:
  PointerAssignment(std::string pointer_name, NodePtr expression)
      : pointer_name_(std::move(pointer_name)),
        expression_(std::move(expression)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
