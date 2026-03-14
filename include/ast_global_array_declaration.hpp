#pragma once

#include "ast_node.hpp"

namespace ast {

class GlobalArrayDeclaration : public Node {
 private:
  std::string identifier_;
  int size_;

 public:
  GlobalArrayDeclaration(std::string identifier, int size)
      : identifier_(std::move(identifier)), size_(size) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;


  void Print(std::ostream& stream) const override;


};

}  // namespace ast

