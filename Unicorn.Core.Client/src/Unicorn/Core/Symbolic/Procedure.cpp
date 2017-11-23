#include "Unicorn/Core/Symbolic/Procedure.hpp"
#include "Unicorn/Core/Symbolic/detail/ProcedureImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
}
}
}

SymbolicObject Procedure::operator()() const
{
	return (*mImpl)();
}

utf8 Procedure::to_string() const
{
	return "procedure("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
