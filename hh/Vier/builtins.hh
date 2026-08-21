#pragma once
#include "parser.hh"
#include <memory>
#include <vector>

namespace Vier::Builtins {
using Vier::Parser::Expr;

using Inputs = std::vector<std::shared_ptr<Expr>>;
using Output = std::shared_ptr<Expr>;

#define DEFBUILTIN(n) auto builtin##n(const Inputs &) -> Output
DEFBUILTIN(Add);
DEFBUILTIN(Sub);
DEFBUILTIN(Mul);
DEFBUILTIN(Div);
DEFBUILTIN(Lt);
DEFBUILTIN(Lte);
DEFBUILTIN(Gt);
DEFBUILTIN(Gte);
DEFBUILTIN(Eq);
DEFBUILTIN(List);
DEFBUILTIN(Nullp);
DEFBUILTIN(Cons);
DEFBUILTIN(Head);
DEFBUILTIN(Rest);
DEFBUILTIN(Princ);
DEFBUILTIN(Not);
DEFBUILTIN(Quit);
DEFBUILTIN(Egg);
#undef DEFBUILTIN
} // namespace Vier::Builtins
