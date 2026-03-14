#pragma once

#include "ast_node.hpp"

namespace ast {

class AddressOf : public Node {
 private:
  std::string identifier_;

 public:
  explicit AddressOf(std::string identifier)
      : identifier_(std::move(identifier)) {}

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
