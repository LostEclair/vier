#include <Vier/prelude.hh>
#include <array>
namespace Vier::Prelude {
const std::string prelude = {
#embed "../vier/prelude.vier" if_empty((princ "W: No prelude was provided?"))
};
} // namespace Vier::Prelude
