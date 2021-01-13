#include "Kros/Core/Symbolic/Procedure.hpp"

#include "Kros/Core/Context.hpp"

#include "Kros/Core/Symbolic/detail/ProcedureImpl.hpp"
#include "Kros/Core/Symbolic/detail/LocalProcedureImpl.hpp"

using namespace std;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

Procedure::Procedure(function<SymbolicObject()> procedure) :
	mImpl(make_shared<LocalProcedureImpl>(move(procedure)))
{
}

utf8 Procedure::to_string() const
{
	return "procedure("s + Context::GetCurrent()->GetDomain()->mRemoteObjects.GetReference(mImpl).to_string() + ")"s;
}

SymbolicObject Procedure::operator()() const
{
	return (*mImpl)();

	//throw BadEvaluation("The Runtime could not evaluate the Invoke expression.");
}
