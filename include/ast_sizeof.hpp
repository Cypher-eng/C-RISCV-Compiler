#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class SizeOfType : public Node {
 private:
  TypeSpecifier type_;

 public:
  explicit SizeOfType(TypeSpecifier type) : type_(type) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

class SizeOfIdentifier : public Node {
 private:
  std::string identifier_;

 public:
  explicit SizeOfIdentifier(std::string identifier)
      : identifier_(std::move(identifier)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
