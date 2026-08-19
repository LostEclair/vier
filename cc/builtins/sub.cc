#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Number;

auto builtinSub(const Inputs &args) -> Output {
  if (args.empty())
    throw std::runtime_error("-: expected at least 1 arg");

  auto first = std::dynamic_pointer_cast<Number>(args[0]);
  if (!first)
    throw std::runtime_error("-: expected number");

  double result = first->value;
  for (size_t i = 1; i < args.size(); ++i) {
    if (auto num = std::dynamic_pointer_cast<Number>(args[i])) {
      result -= num->value;
    } else {
      throw std::runtime_error("-: expected number");
    }
  }
  return std::make_shared<Number>(result, false);
}
} // namespace Vier::Builtins
