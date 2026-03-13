#pragma once

#include "ast_node.hpp"

namespace ast {

class ArrayAccess : public Node {
 private:
  std::string identifier_;
  NodePtr index_;

 public:
  ArrayAccess(std::string identifier, NodePtr index)
      : identifier_(std::move(identifier)), index_(std::move(index)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast

