#include <iostream>

#include "ast_context.hpp"

void EmitWhile(std::ostream& out, AstContext& ctx,
               void (*EmitCondition)(std::ostream&, AstContext&),
               void (*EmitBody)(std::ostream&, AstContext&)) {
  std::string L_start = ctx.NewLabel();
  std::string L_end = ctx.NewLabel();

  out << L_start << ":\n";

  EmitCondition(out, ctx);  // result in t0
  out << "  beq t0, zero, " << L_end << "\n";

  EmitBody(out, ctx);

  out << "  j " << L_start << "\n";
  out << L_end << ":\n";
}
