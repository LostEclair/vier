#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::List, Vier::Parser::Atom;

auto builtinCons(const Inputs &args) -> Output {
  if (args.size() != 2)
    throw std::runtime_error("cons: expected 2 args");

  auto result = std::make_shared<List>();
  result->items = {args[0]};

  if (auto list = std::dynamic_pointer_cast<List>(args[1])) {
    result->items.insert(result->items.end(), list->items.begin(),
                         list->items.end());
    result->tail = list->tail;
  } else if (auto atom = std::dynamic_pointer_cast<Atom>(args[1])) {
    if (atom->value != "()") {
      result->tail = args[1];
    }
  }

  return result;
}
} // namespace Vier::Builtins
