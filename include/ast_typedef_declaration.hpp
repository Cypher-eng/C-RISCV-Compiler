#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class TypedefDeclaration : public Node {
 private:
  TypeSpecifier type_;
  std::string alias_;

 public:
  TypedefDeclaration(TypeSpecifier type, std::string alias)
      : type_(type), alias_(std::move(alias)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
