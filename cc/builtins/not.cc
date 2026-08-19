#include <Vier/builtins.hh>
#include <memory>
#include <stdexcept>
namespace Vier::Builtins {
using Vier::Parser::T, Vier::Parser::Nil;

auto builtinNot(const Inputs &args) -> Output {
  if (args.size() != 1)
    throw std::runtime_error("not: expected exactly 1 argument");
  if (std::dynamic_pointer_cast<Nil>(args[0]))
    return std::make_shared<T>();
  return std::make_shared<Nil>();
}
} // namespace Vier::Builtins
