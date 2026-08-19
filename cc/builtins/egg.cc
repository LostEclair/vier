#include <Vier/builtins.hh>
#include <memory>
#include <print>
namespace Vier::Builtins {
using Vier::Parser::Nil;

auto builtinEgg([[maybe_unused]] const Inputs &args) -> Output {
  std::println("This is the egg!");
  return std::make_shared<Nil>();
}
} // namespace Vier::Builtins
