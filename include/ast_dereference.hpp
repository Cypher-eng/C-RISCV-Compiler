#pragma once

#include "ast_node.hpp"

namespace ast {

class Dereference : public Node {
 private:
  std::string identifier_;

 public:
  explicit Dereference(std::string identifier)
      : identifier_(std::move(identifier)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
