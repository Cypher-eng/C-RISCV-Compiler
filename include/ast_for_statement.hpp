#pragma once

#include "ast_node.hpp"

namespace ast {

class ForStatement : public Node {
private:
    NodePtr init_;
    NodePtr condition_;
    NodePtr update_;
    NodePtr statement_;

public:
    ForStatement(NodePtr init, NodePtr condition, NodePtr update, NodePtr statement)
        : init_(std::move(init)),
          condition_(std::move(condition)),
          update_(std::move(update)),
          statement_(std::move(statement)) {}

    void EmitRISC(std::ostream& stream, Context& context) const override;
    void Print(std::ostream& stream) const override;
};

} // namespace ast


