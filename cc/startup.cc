#include "Vier/messages.hh"
#include <Vier/vier.hh>
#include <iostream>
#include <print>
#include <string>

auto repl(Vier::Parser::Eval &) -> void;
auto evalPrelude(Vier::Parser::Eval &) -> void;

auto main(void) -> int {
  Vier::Messages::say("Vier version {}.{}.{}", Vier::Version::major,
                      Vier::Version::minor, Vier::Version::patch);
  Vier::Messages::say("This project is subject of the MIT license.");

  Vier::Parser::Eval evaluator;
  ::repl(evaluator);

  return 0;
}

auto repl(Vier::Parser::Eval &evaluator) -> void {
  auto evalEnv = evaluator.getGlobalEnv();

  try {
    Vier::Messages::say("Evaluating prelude...");
    evalPrelude(evaluator);
  } catch (const std::exception &e) {
    Vier::Messages::say("E: failed to load prelude: {}", e.what());
    return;
  }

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
      std::cout << ";=> ";
      Vier::Parser::Parser::print(result);
      std::cout << "\n";
    } catch (const std::exception &e) {
      Vier::Messages::say("E: {}", e.what());
    }
  }
}

auto evalPrelude(Vier::Parser::Eval &evaluator) -> void {
  auto env = evaluator.getGlobalEnv();
  Vier::Parser::Parser parser(Vier::Prelude::prelude);
  std::vector<std::shared_ptr<Vier::Parser::Expr>> forms;
  parser.parseAll(forms);
  for (const auto &form : forms)
    evaluator.eval(form, env);
}
