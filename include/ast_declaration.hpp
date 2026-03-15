#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class Declaration : public Node {
 private:
  TypeSpecifier type_;
  std::string identifier_;
  NodePtr initializer_;
  bool is_pointer_;

 public:
  explicit Declaration(TypeSpecifier type, std::string identifier,
                       NodePtr initializer = nullptr, bool is_pointer = false)
      : type_(type),
        identifier_(std::move(identifier)),
        initializer_(std::move(initializer)),
        is_pointer_(is_pointer) {}

  TypeSpecifier GetType() const { return type_; }
  bool IsPointer() const { return is_pointer_; }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
