#pragma once

#include "ast_node.hpp"

namespace ast {

class Declaration : public Node {
 private:
  std::string identifier_;
  NodePtr initial_value_;

 public:
  Declaration(std::string identifier, NodePtr initial_value)
      : identifier_(std::move(identifier)),
        initial_value_(std::move(initial_value)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
