#include <Vier/version.hh>
#include <format>
namespace Vier::Version {
constexpr int major = VIER_MAJOR, minor = VIER_MINOR, patch = VIER_PATCH;
const std::string versionString = std::format("{}.{}.{}", major, minor, patch);
} // namespace Vier::Version
