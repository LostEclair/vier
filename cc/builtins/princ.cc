#include <Vier/builtins.hh>
#include <iostream>
#include <stdexcept>
namespace Vier::Builtins {
using Vier::Parser::String, Vier::Parser::Nil;

auto builtinPrinc(const Inputs &args) -> Output {
  if (args.size() < 1)
    throw std::runtime_error("princ: expected 1 args");

  for (size_t i = 0; i < args.size(); ++i) {
    auto s = std::dynamic_pointer_cast<String>(args[i]);
    if (!s)
      throw std::runtime_error("princ: expected string");

    if (i > 0)
      std::cout << ' ';

    std::cout << s->value;
  }

  std::cout << '\n';

  return std::make_shared<Nil>();
}
} // namespace Vier::Builtins
