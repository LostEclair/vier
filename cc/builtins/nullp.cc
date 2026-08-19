#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::List, Vier::Parser::Atom, Vier::Parser::String,
    Vier::Parser::T, Vier::Parser::Nil;

auto builtinNullp(const Inputs &args) -> Output {
  if (args.size() != 1)
    throw std::runtime_error("null?: expected exactly 1 argument");
  const auto what = args[0];
  if (auto l = std::dynamic_pointer_cast<List>(what)) {
    if (l->items.empty())
      return std::make_shared<T>();
    else
      return std::make_shared<Nil>();
  } else if (auto a = std::dynamic_pointer_cast<Atom>(what)) {
    if (a->value == "()")
      return std::make_shared<T>();
    else
      return std::make_shared<Nil>();
  } else if (auto s = std::dynamic_pointer_cast<String>(what)) {
    if (s->value.empty())
      return std::make_shared<T>();
    else
      return std::make_shared<Nil>();
  }
  return std::make_shared<T>();
}
} // namespace Vier::Builtins
