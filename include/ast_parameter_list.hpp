#pragma once

#include "ast_context.hpp"
#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class ParameterList : public Node {
 private:
  std::vector<Context::ParamData> parameters_;

 public:
  explicit ParameterList(TypeSpecifier type, std::string first_parameter,
                         bool is_pointer = false) {
    parameters_.push_back({type, std::move(first_parameter), is_pointer});
  }

  void AddParameter(TypeSpecifier type, std::string parameter,
                    bool is_pointer = false) {
    parameters_.push_back({type, std::move(parameter), is_pointer});
  }

  const std::vector<Context::ParamData>& GetParameters() const {
    return parameters_;
  }

  void EmitRISC(std::ostream& stream, Context& context) const override;
  void Print(std::ostream& stream) const override;
};

}  // namespace ast
