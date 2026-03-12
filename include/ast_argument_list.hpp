#pragma once

#include "ast_node.hpp"

namespace ast {

class ArgumentList : public Node {
 private:
  std::vector<NodePtr> arguments_;

 public:
  explicit ArgumentList(NodePtr first_argument) {
    arguments_.push_back(std::move(first_argument));
  }

  void AddArgument(NodePtr argument) {
    arguments_.push_back(std::move(argument));
  }

  const std::vector<NodePtr>& GetArguments() const {
    return arguments_;
  }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast

