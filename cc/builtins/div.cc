#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Number;

auto builtinDiv(const Inputs &args) -> Output {
  if (args.size() != 2)
    throw std::runtime_error("/: expected 2 args");

  auto a = std::dynamic_pointer_cast<Number>(args[0]);
  auto b = std::dynamic_pointer_cast<Number>(args[1]);
  if (!a || !b)
    throw std::runtime_error("/: expected numbers");
  if (b->value == 0)
    throw std::runtime_error("/: division by zero");

  return std::make_shared<Number>(a->value / b->value, false);
}
} // namespace Vier::Builtins
