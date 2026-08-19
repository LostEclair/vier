#include <Vier/vier.hh>
#include <iostream>
#include <print>
#include <string>

auto repl(Vier::Parser::Eval&) -> void;

auto main(void) -> int {
  std::println("Vier version {}.{}.{}", Vier::Version::major,
               Vier::Version::minor, Vier::Version::patch);
  std::println("This project is subject of the MIT license.");

  Vier::Parser::Eval evaluator;
  ::repl(evaluator);

  return 0;
}

auto repl(Vier::Parser::Eval &evaluator) -> void {
  auto evalEnv = evaluator.getGlobalEnv();

  std::println("Evaluating prelude...TBD");

  while (std::cin) {
    std::string l;
    std::cout << Vier::Const::Prompt;
    std::getline(std::cin, l);
    if (l.empty())
      continue;

    try {
      Vier::Parser::Parser p(l);
      const auto expr = p.parse();
      if (!expr)
        continue;

      auto result = evaluator.eval(expr, evalEnv);
      Vier::Parser::Parser::print(result);
      std::cout << "\n";
    } catch (const std::exception &e) {
      std::println("E: {}", e.what());
    }
  }
}
