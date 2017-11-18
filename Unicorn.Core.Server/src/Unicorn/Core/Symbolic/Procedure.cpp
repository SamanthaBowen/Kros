#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"
#include "Unicorn/Core/Symbolic/detail/ProcedureImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

utf8 Procedure::to_string() const
{
	return "procedure("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}

SymbolicObject Procedure::operator()() const
{
	return (*mImpl)();

	//throw BadEvaluation("The Runtime could not evaluate the Invoke expression.");
}
