#include <Vier/builtins.hh>
#include <stdexcept>
#include <iostream>
namespace Vier::Builtins {
using Vier::Parser::String, Vier::Parser::Nil;

auto builtinPrinc(const Inputs &args) -> Output {
  if (args.size() != 1)
    throw std::runtime_error("princ: expected 1 args");
  auto s = std::dynamic_pointer_cast<String>(args[0]);
  if (!s)
    throw std::runtime_error("princ: expected string");

  std::cout << s->value << "\n";

  return std::make_shared<Nil>();
}
} // namespace Vier::Builtins
