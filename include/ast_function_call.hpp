#pragma once

#include "ast_node.hpp"

namespace ast {

class FunctionCall : public Node {
 private:
  std::string function_name_;
  NodePtr arguments_;

 public:
  FunctionCall(std::string function_name, NodePtr arguments)
      : function_name_(std::move(function_name)),
        arguments_(std::move(arguments)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast

