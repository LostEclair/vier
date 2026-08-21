#include <Vier/builtins.hh>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <utility>
namespace Vier::Builtins {
using Vier::Parser::Nil, Vier::Parser::Number;

auto builtinQuit(const Inputs &args) -> Output {
  int exitCode = 0;

  if (args.size() > 1)
    throw std::runtime_error("si:quit: Expected either 1, or no args.");

  if (args.size() == 1) {
    auto providedCode = std::dynamic_pointer_cast<Parser::Number>(args[0]);
    if (!providedCode)
      throw std::runtime_error("si:quit: Code must be a number");
    if (!providedCode->is_int)
      throw std::runtime_error("si:quit: Code must be an integer");
    exitCode = providedCode->value;
  }

  std::exit(exitCode);
  std::unreachable();
}
} // namespace Vier::Builtins
