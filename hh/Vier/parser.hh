#pragma once

#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Vier::Parser {
struct Expr {
  virtual ~Expr() = default;
};

struct Nil : Expr {};
struct T : Expr {};

using Func =
    std::shared_ptr<Expr> (*)(const std::vector<std::shared_ptr<Expr>> &);

struct String : Expr {
  std::string value;
  explicit String(std::string v);
};

struct Atom : Expr {
  std::string value;
  explicit Atom(std::string v);
};

struct Number : Expr {
  double value;
  bool is_int;
  Number(double v, bool i);
};

struct List : Expr {
  std::vector<std::shared_ptr<Expr>> items;
  std::shared_ptr<Expr> tail;
  List();
};

struct Env {
  std::map<std::string, std::shared_ptr<Expr>> bindings;
  std::shared_ptr<Env> parent;

  auto get(const std::string &name) -> std::shared_ptr<Expr>;
  auto set(const std::string &name, std::shared_ptr<Expr> value) -> void;
};

struct Lambda : Expr {
  std::vector<std::string> params;
  std::shared_ptr<Expr> body;
  std::shared_ptr<Env> closure;
};

struct BuiltinFunc : Expr {
  Func fn;
  explicit BuiltinFunc(Func f) : fn(f) {}
};

class Parser {
public:
  explicit Parser(const std::string &input);
  auto parse() -> std::shared_ptr<Expr>;
  auto parseAll(std::vector<std::shared_ptr<Expr>> &result) -> void;

  static auto print(const std::shared_ptr<Expr> &expr) -> void;

private:
  std::vector<std::string> tokens;
  size_t pos;

  static auto tokenize(const std::string &input) -> std::vector<std::string>;
  static auto isDelimiter(char c) -> bool;
  static auto tryParseNumber(const std::string &s) -> std::optional<double>;
  static auto isInteger(double v) -> bool;

  auto parseExpr() -> std::shared_ptr<Expr>;
  auto parseQuote(const std::string &quote_type) -> std::shared_ptr<Expr>;
  auto parseList() -> std::shared_ptr<Expr>;
};

class Eval {
public:
  explicit Eval();

  auto eval(const std::shared_ptr<Expr> &expr, std::shared_ptr<Env> env)
      -> std::shared_ptr<Expr>;

  auto apply(const std::shared_ptr<Expr> &func,
             const std::vector<std::shared_ptr<Expr>> &args,
             std::shared_ptr<Env> env) -> std::shared_ptr<Expr>;

  auto getGlobalEnv() -> std::shared_ptr<Env>;

private:
  std::shared_ptr<Env> globalEnv;

  auto isTruthy(const std::shared_ptr<Expr> &expr) -> bool;
  auto isSpecialForm(const std::string &name) -> bool;
  auto evalSpecialForm(const std::string &name,
                       const std::shared_ptr<List> &list,
                       std::shared_ptr<Env> env) -> std::shared_ptr<Expr>;
};
} // namespace Vier::Parser
