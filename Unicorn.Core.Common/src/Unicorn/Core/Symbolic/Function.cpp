#include "Function.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	uint64_t GetFunctionIndex(const Function &function);
}
}
}

utf8 Function::to_string() const
{
	return "function("s + CurrentContext::GetFunctionIndex(*this) + ")"s;
}
