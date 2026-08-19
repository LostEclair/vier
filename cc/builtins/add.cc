#include <Vier/builtins.hh>
namespace Vier::Builtins {
using Vier::Parser::Number;

auto builtinAdd(const Inputs &args) -> Output {
  double sum = 0;
  for (const auto &arg : args) {
    if (auto num = std::dynamic_pointer_cast<Number>(arg)) {
      sum += num->value;
    } else {
      throw std::runtime_error("+: expected number");
    }
  }
  return std::make_shared<Number>(sum, false);
}
} // namespace Vier::Builtins
