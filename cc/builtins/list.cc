#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::List;

auto builtinList(const Inputs &args) -> Output {
  auto list = std::make_shared<List>();
  list->items = args;
  return list;
}
} // namespace Vier::Builtins
