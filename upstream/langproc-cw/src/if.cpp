#include <iostream>

#include "ast_context.hpp"

void EmitIf(std::ostream& out, AstContext& ctx,
            void (*EmitCondition)(std::ostream&, AstContext&),
            void (*EmitThen)(std::ostream&, AstContext&),
            void (*EmitElse)(std::ostream&, AstContext&)) {
  std::string L_else = ctx.NewLabel();
  std::string L_end = ctx.NewLabel();

  EmitCondition(out, ctx);  // condition result in t0
  out << "  beq t0, zero, " << L_else << "\n";

  EmitThen(out, ctx);
  out << "  j " << L_end << "\n";

  out << L_else << ":\n";
  if (EmitElse) EmitElse(out, ctx);

  out << L_end << ":\n";
}
