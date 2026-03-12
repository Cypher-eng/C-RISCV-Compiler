#pragma once

#include "ast_node.hpp"

namespace ast {

class ContinueStatement : public Node {
public:
    ContinueStatement() = default;

    void EmitRISC(std::ostream& stream, Context& context) const override;
    void Print(std::ostream& stream) const override;
};

} // namespace ast
