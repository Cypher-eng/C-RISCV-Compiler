#pragma once

#include "ast_node.hpp"

namespace ast {

class ParameterList : public Node {
 private:
  std::vector<std::string> parameters_;

 public:
  explicit ParameterList(std::string first_parameter) {
    parameters_.push_back(std::move(first_parameter));
  }

  void AddParameter(std::string parameter) {
    parameters_.push_back(std::move(parameter));
  }

  const std::vector<std::string>& GetParameters() const {
    return parameters_;
  }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast

