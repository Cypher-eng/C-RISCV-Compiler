#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class TypedefDeclaration : public Node {
 private:
  TypeSpecifier type_;
  std::string alias_;
  bool is_pointer_;

 public:
  TypedefDeclaration(TypeSpecifier type, std::string alias,
                     bool is_pointer = false)
      : type_(type), alias_(std::move(alias)), is_pointer_(is_pointer) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
