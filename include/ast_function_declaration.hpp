#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class FunctionDeclaration : public Node {
 private:
  TypeSpecifier return_type_;
  std::string function_name_;
  NodePtr parameters_;

 public:
  FunctionDeclaration(TypeSpecifier return_type,
                      std::string function_name,
                      NodePtr parameters)
      : return_type_(return_type),
        function_name_(std::move(function_name)),
        parameters_(std::move(parameters)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
