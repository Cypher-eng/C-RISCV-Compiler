#pragma once

#include "ast_node.hpp"

namespace ast {

class Declaration : public Node {
private:
    std::string identifier_;
    NodePtr initializer_;

public:
    explicit Declaration(std::string identifier, NodePtr initializer = nullptr)
        : identifier_(std::move(identifier)),
          initializer_(std::move(initializer)) {}

    void EmitRISC(std::ostream& stream, Context& context) const override;
    void Print(std::ostream& stream) const override;
};

} // namespace ast

