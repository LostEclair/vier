#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Number, Vier::Parser::Atom, Vier::Parser::T,
    Vier::Parser::Nil;

auto builtinLte(const Inputs &args) -> Output {
  if (args.size() != 2)
    throw std::runtime_error("<=: expected 2 args");

  auto a = std::dynamic_pointer_cast<Number>(args[0]);
  auto b = std::dynamic_pointer_cast<Number>(args[1]);
  if (!a || !b)
    throw std::runtime_error("<=: expected numbers");

  if (a->value <= b->value)
    return std::make_shared<T>();
  else
    return std::make_shared<Nil>();
}
} // namespace Vier::Builtins
