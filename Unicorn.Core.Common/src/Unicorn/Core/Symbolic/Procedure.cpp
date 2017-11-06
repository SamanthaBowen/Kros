#include "Procedure.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	uint64_t GetProcedureIndex(const Procedure &procedure);
}
}
}

utf8 Procedure::to_string() const
{
	return "procedure("s + CurrentContext::GetProcedureIndex(*this) + ")"s;
}
