#include <Vier/builtins.hh>
#include <Vier/parser.hh>
#include <Vier/version.hh>
#include <cctype>
#include <cmath>
#include <format>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>

using namespace Vier::Parser;

Atom::Atom(std::string v) : value(std::move(v)) {}

Number::Number(double v, bool i) : value(v), is_int(i) {}

List::List() : tail(nullptr) {}

String::String(std::string v) : value(std::move(v)) {}

Parser::Parser(const std::string &input) : tokens(tokenize(input)), pos(0) {}

auto Parser::parse() -> std::shared_ptr<Expr> {
  if (pos >= tokens.size())
    return nullptr;
  return parseExpr();
}

auto Parser::parseAll(std::vector<std::shared_ptr<Expr>> &result) -> void {
  while (pos < tokens.size()) {
    auto expr = parseExpr();
    if (expr)
      result.push_back(expr);
  }
}

auto Parser::tokenize(const std::string &input) -> std::vector<std::string> {
  std::vector<std::string> tokens;
  tokens.reserve(input.size() / 4);
  std::string current;

  for (size_t i = 0; i < input.length(); ++i) {
    char c = input[i];

    if (c == ';') {
      while (i < input.length() && input[i] != '\n')
        ++i;
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      continue;
    }

    if (c == '"') {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      std::string str = "\"";
      ++i;
      while (i < input.length() && input[i] != '"') {
        if (input[i] == '\\' && i + 1 < input.length()) {
          str += input[i++];
          str += input[i];
        } else {
          str += input[i];
        }
        ++i;
      }
      if (i < input.length())
        str += input[i];
      tokens.push_back(str);
      continue;
    }

    if (isDelimiter(c)) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
      tokens.push_back(std::string(1, c));
    } else if (std::isspace(c)) {
      if (!current.empty()) {
        tokens.push_back(current);
        current.clear();
      }
    } else {
      current += c;
    }
  }
  if (!current.empty())
    tokens.push_back(current);
  return tokens;
}

auto Parser::isDelimiter(char c) -> bool {
  return c == '(' || c == ')' || c == '[' || c == ']' || c == '\'' ||
         c == '`' || c == ',' || c == '.';
}

auto Parser::tryParseNumber(const std::string &s) -> std::optional<double> {
  if (s.empty())
    return std::nullopt;

  size_t i = 0;
  if (s[0] == '-' || s[0] == '+')
    ++i;
  if (i >= s.length())
    return std::nullopt;

  bool has_dot = false;
  while (i < s.length()) {
    if (s[i] == '.') {
      if (has_dot)
        return std::nullopt;
      has_dot = true;
    } else if (!std::isdigit(s[i])) {
      return std::nullopt;
    }
    ++i;
  }

  try {
    return std::stod(s);
  } catch (...) {
    return std::nullopt;
  }
}

auto Parser::isInteger(double v) -> bool {
  return std::floor(v) == v && v >= -1e15 && v <= 1e15;
}

auto Parser::parseExpr() -> std::shared_ptr<Expr> {
  if (pos >= tokens.size()) {
    throw std::runtime_error("unexpected end of input");
  }

  const auto &tok = tokens[pos];

  if (tok == "'" || tok == "`" || tok == ",") {
    return parseQuote(tok);
  }

  if (tok == "(" || tok == "[") {
    return parseList();
  }

  if (tok == ")" || tok == "]" || tok == ".") {
    throw std::runtime_error("unexpected token: " + tok);
  }

  if (tok[0] == '"') {
    pos++;
    std::string str = tok.substr(1, tok.length() - 2);
    std::string result;
    for (size_t i = 0; i < str.length(); ++i) {
      if (str[i] == '\\' && i + 1 < str.length()) {
        switch (str[i + 1]) {
        case 'n':
          result += '\n';
          ++i;
          break;
        case 't':
          result += '\t';
          ++i;
          break;
        case 'r':
          result += '\r';
          ++i;
          break;
        case '"':
          result += '"';
          ++i;
          break;
        case '\\':
          result += '\\';
          ++i;
          break;
        default:
          result += str[i];
        }
      } else {
        result += str[i];
      }
    }
    return std::make_shared<String>(result);
  }

  pos++;

  if (auto num = tryParseNumber(tok)) {
    return std::make_shared<Number>(*num, isInteger(*num));
  }

  return std::make_shared<Atom>(tok);
}

auto Parser::parseQuote(const std::string &quote_type)
    -> std::shared_ptr<Expr> {
  pos++;
  auto quoted = parseExpr();
  auto list = std::make_shared<List>();

  if (quote_type == "'") {
    list->items.push_back(std::make_shared<Atom>("quote"));
  } else if (quote_type == "`") {
    list->items.push_back(std::make_shared<Atom>("quasiquote"));
  } else {
    list->items.push_back(std::make_shared<Atom>("unquote"));
  }
  list->items.push_back(quoted);
  return list;
}

auto Parser::parseList() -> std::shared_ptr<Expr> {
  char open = tokens[pos][0];
  char close = (open == '(') ? ')' : ']';
  pos++;

  auto list = std::make_shared<List>();

  while (pos < tokens.size() && tokens[pos][0] != close) {
    if (tokens[pos] == ".") {
      if (list->items.empty()) {
        throw std::runtime_error("improper list: dot at start");
      }
      if (list->tail) {
        throw std::runtime_error("improper list: multiple dots");
      }

      pos++;
      list->tail = parseExpr();

      if (pos >= tokens.size() || tokens[pos][0] != close) {
        throw std::runtime_error(
            "improper list: expected closing paren after tail");
      }
      pos++;
      return list;
    }

    list->items.push_back(parseExpr());
  }

  if (pos >= tokens.size()) {
    throw std::runtime_error("unclosed list");
  }

  pos++;
  return list;
}

auto Parser::print(const std::shared_ptr<Expr> &expr) -> void {
  if (!expr)
    return;

  if (auto num = std::dynamic_pointer_cast<Number>(expr)) {
    if (num->is_int) {
      std::cout << (long long)num->value;
    } else {
      std::cout << num->value;
    }
  } else if (auto atom = std::dynamic_pointer_cast<Atom>(expr)) {
    std::cout << atom->value;
  } else if (auto list = std::dynamic_pointer_cast<List>(expr)) {
    std::cout << "(";
    for (size_t i = 0; i < list->items.size(); ++i) {
      if (i > 0)
        std::cout << " ";
      print(list->items[i]);
    }
    if (list->tail) {
      std::cout << " . ";
      print(list->tail);
    }
    std::cout << ")";
  } else if (std::dynamic_pointer_cast<Nil>(expr)) {
    std::cout << "nil";
  } else if (std::dynamic_pointer_cast<T>(expr)) {
    std::cout << "t";
  } else if (auto s = std::dynamic_pointer_cast<String>(expr)) {
    std::cout << "\"" << s->value << "\"";
  }
}

Eval::Eval() {
  globalEnv = std::make_shared<Env>();
  globalEnv->parent = nullptr;

  globalEnv->set("nil", std::make_shared<Nil>());
  globalEnv->set("t", std::make_shared<T>());

  globalEnv->set("+",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinAdd));
  globalEnv->set("-",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinSub));
  globalEnv->set("*",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinMul));
  globalEnv->set("/",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinDiv));

  globalEnv->set("<",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinLt));
  globalEnv->set("<=",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinLte));
  globalEnv->set(">",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinGt));
  globalEnv->set(">=",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinGte));
  globalEnv->set("=",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinEq));

  globalEnv->set("list",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinList));
  globalEnv->set("null?",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinNullp));
  globalEnv->set("cons",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinCons));

  globalEnv->set("head",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinHead));
  globalEnv->set("rest",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinRest));

  globalEnv->set("princ",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinPrinc));

  globalEnv->set("not",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinNot));

  globalEnv->set("si:version",
                 std::make_shared<String>(Vier::Version::versionString));
  globalEnv->set("si:version-major",
                 std::make_shared<Number>(Vier::Version::major, true));
  globalEnv->set("si:version-minor",
                 std::make_shared<Number>(Vier::Version::minor, true));
  globalEnv->set("si:version-patch",
                 std::make_shared<Number>(Vier::Version::patch, true));

  globalEnv->set("si:quit",
                 std::make_shared<BuiltinFunc>(&Vier::Builtins::builtinQuit));
}

auto Eval::getGlobalEnv() -> std::shared_ptr<Env> { return globalEnv; }

auto Eval::isTruthy(const std::shared_ptr<Expr> &expr) -> bool {
  if (std::dynamic_pointer_cast<Nil>(expr)) {
    return false;
  }
  return true;
}

auto Eval::isSpecialForm(const std::string &name) -> bool {
  return name == "define" || name == "defun" || name == "if" ||
         name == "lambda" || name == "quote" || name == "quasiquote" ||
         name == "unquote" || name == "progn";
}

auto Eval::evalSpecialForm(const std::string &name,
                           const std::shared_ptr<List> &list,
                           std::shared_ptr<Env> env) -> std::shared_ptr<Expr> {
  if (name == "quote") {
    if (list->items.size() != 2) {
      throw std::runtime_error("quote: expected 1 arg");
    }
    return list->items[1];
  }

  if (name == "define") {
    if (list->items.size() < 3) {
      throw std::runtime_error("define: expected at least 2 args");
    }

    auto var = std::dynamic_pointer_cast<Atom>(list->items[1]);
    if (!var) {
      throw std::runtime_error("define: first arg must be atom");
    }

    auto value = eval(list->items[2], env);
    env->set(var->value, value);
    return var;
  }

  if (name == "progn") {
    std::shared_ptr<Expr> result = std::make_shared<Nil>();

    for (size_t i = 1; i < list->items.size(); ++i) {
      result = eval(list->items[i], env);
    }

    return result;
  }

  if (name == "defun") {
    if (list->items.size() < 4)
      throw std::runtime_error(
          "defun: expected function name, lambda-list, and body");

    auto name_atom = std::dynamic_pointer_cast<Atom>(list->items[1]);
    if (!name_atom)
      throw std::runtime_error("defun: function name must be an atom");

    auto lambda_list = std::dynamic_pointer_cast<List>(list->items[2]);
    if (!lambda_list)
      throw std::runtime_error("defun: lambda-list must be a list");

    auto lambda = std::make_shared<Lambda>();
    lambda->closure = env;

    for (const auto &param : lambda_list->items) {
      auto atom = std::dynamic_pointer_cast<Atom>(param);
      if (!atom)
        throw std::runtime_error("defun: lambda-list parameters must be atoms");
      lambda->params.push_back(atom->value);
    }

    auto body = std::make_shared<List>();
    body->items.push_back(std::make_shared<Atom>("progn"));
    for (size_t i = 3; i < list->items.size(); ++i)
      body->items.push_back(list->items[i]);
    lambda->body = body;

    env->set(name_atom->value, lambda);

    return name_atom;
  }

  if (name == "if") {
    if (list->items.size() < 4)
      throw std::runtime_error("if: expected at least 3 args");

    auto cond = eval(list->items[1], env);
    if (isTruthy(cond))
      return eval(list->items[2], env);
    else
      return eval(list->items[3], env);
  }

  if (name == "lambda") {
    if (list->items.size() < 3)
      throw std::runtime_error("lambda: expected at least 2 args");

    auto params_list = std::dynamic_pointer_cast<List>(list->items[1]);
    if (!params_list)
      throw std::runtime_error("lambda: first arg must be list");

    auto lambda = std::make_shared<Lambda>();
    lambda->closure = env;
    lambda->body = list->items[2];

    for (const auto &param : params_list->items) {
      auto atom = std::dynamic_pointer_cast<Atom>(param);
      if (!atom)
        throw std::runtime_error("lambda: params must be atoms");
      lambda->params.push_back(atom->value);
    }

    return lambda;
  }

  throw std::runtime_error("unknown special form: " + name);
}

auto Eval::apply(const std::shared_ptr<Expr> &func,
                 const std::vector<std::shared_ptr<Expr>> &args,
                 [[maybe_unused]] std::shared_ptr<Env> env)
    -> std::shared_ptr<Expr> {
  if (auto builtin = std::dynamic_pointer_cast<BuiltinFunc>(func)) {
    return builtin->fn(args);
  }

  if (auto lambda = std::dynamic_pointer_cast<Lambda>(func)) {
    if (lambda->params.size() != args.size()) {
      throw std::runtime_error("lambda: arg count mismatch");
    }

    auto call_env = std::make_shared<Env>();
    call_env->parent = lambda->closure;

    for (size_t i = 0; i < lambda->params.size(); ++i) {
      call_env->set(lambda->params[i], args[i]);
    }

    return eval(lambda->body, call_env);
  }

  throw std::runtime_error("cannot apply non-function");
}

auto Eval::eval(const std::shared_ptr<Expr> &expr, std::shared_ptr<Env> env)
    -> std::shared_ptr<Expr> {
  if (std::dynamic_pointer_cast<Number>(expr)) {
    return expr;
  }

  if (auto atom = std::dynamic_pointer_cast<Atom>(expr)) {
    return env->get(atom->value);
  }

  if (auto s = std::dynamic_pointer_cast<String>(expr)) {
    return expr;
  }

  if (auto list = std::dynamic_pointer_cast<List>(expr)) {
    if (list->items.empty()) {
      throw std::runtime_error("cannot eval empty list");
    }

    auto first = std::dynamic_pointer_cast<Atom>(list->items[0]);
    if (first && isSpecialForm(first->value)) {
      return evalSpecialForm(first->value, list, env);
    }

    auto func = eval(list->items[0], env);
    std::vector<std::shared_ptr<Expr>> args;
    for (size_t i = 1; i < list->items.size(); ++i) {
      args.push_back(eval(list->items[i], env));
    }

    return apply(func, args, env);
  }

  throw std::runtime_error("unknown expr type");
}

auto Env::get(const std::string &name) -> std::shared_ptr<Expr> {
  auto it = bindings.find(name);
  if (it != bindings.end()) {
    return it->second;
  }
  if (parent) {
    return parent->get(name);
  }
  throw std::runtime_error("undefined: " + name);
}

auto Env::set(const std::string &name, std::shared_ptr<Expr> value) -> void {
  bindings[name] = value;
}
