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

auto builtinRest(const Inputs &args) -> Output {
  if (args.size() != 1)
    throw std::runtime_error("rest: expected 1 arg");

  auto list = std::dynamic_pointer_cast<List>(args[0]);
  if (!list)
    throw std::runtime_error("rest: expected list");

  auto result = std::make_shared<List>();

  if (list->items.size() > 1)
    result->items.assign(list->items.begin() + 1, list->items.end());

  result->tail = list->tail;
  if (result->items.empty() && !result->tail)
    return std::make_shared<Nil>();

  return result;
}
} // namespace Vier::Builtins
