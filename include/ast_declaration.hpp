#pragma once

#include "ast_node.hpp"
#include "ast_type_specifier.hpp"

namespace ast {

class Declaration : public Node {
private:
    TypeSpecifier type_;
    std::string identifier_;
    NodePtr initializer_;

public:

    explicit Declaration(TypeSpecifier type, std::string identifier, NodePtr initializer = nullptr)
        : type_(type),
          identifier_(std::move(identifier)),
          initializer_(std::move(initializer)) {}


    TypeSpecifier GetType() const { return type_; }

    void EmitRISC(std::ostream& stream, Context& context) const override;
    void Print(std::ostream& stream) const override;
};

} // namespace ast
