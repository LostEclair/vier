#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Number;

auto builtinMul(const Inputs &args) -> Output {
  double prod = 1;
  for (const auto &arg : args) {
    if (auto num = std::dynamic_pointer_cast<Number>(arg)) {
      prod *= num->value;
    } else {
      throw std::runtime_error("*: expected number");
    }
  }
  return std::make_shared<Number>(prod, false);
}
} // namespace Vier::Builtins
