#pragma once
#include <format>
#include <print>
#include <string_view>
namespace Vier::Messages {
template <typename... T>
auto say(const std::format_string<T...> f, T &&...args) -> void {
  std::print(";");
  std::println(f, std::forward<T>(args)...);
}
} // namespace Vier::Messages
