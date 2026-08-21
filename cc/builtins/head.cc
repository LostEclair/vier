#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Atom, Vier::Parser::List, Vier::Parser::Nil;

auto builtinHead(const Inputs &args) -> Output {
  if (args.size() != 1)
    throw std::runtime_error("head: expected 1 arg");

  auto list = std::dynamic_pointer_cast<List>(args[0]);
  if (!list)
    throw std::runtime_error("head: expected list");

  if (list->items.empty())
    return std::make_shared<Nil>();

  return list->items.front();
}
} // namespace Vier::Builtins
