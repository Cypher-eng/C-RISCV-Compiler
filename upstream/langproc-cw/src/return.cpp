#include <iostream>

#include "ast_context.hpp"

void EmitReturn(std::ostream& out, AstContext& ctx,
                void (*EmitExpr)(std::ostream&, AstContext&)) {
  EmitExpr(out, ctx);
  out << "  mv a0, t0\n";
}
