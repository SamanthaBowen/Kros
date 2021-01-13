#include "Kros/Core/Symbolic/Procedure.hpp"
#include "Kros/Core/Symbolic/detail/ProcedureImpl.hpp"
#include "Kros/Core/Symbolic/detail/LocalProcedureImpl.hpp"

using namespace std;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

namespace Kros
{
namespace Core
{
namespace CurrentContext
{
	RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
}
}
}

Procedure::Procedure(function<SymbolicObject()> procedure) :
	mImpl(make_shared<LocalProcedureImpl>(move(procedure)))
{
}

SymbolicObject Procedure::operator()() const
{
	return (*mImpl)();
}

utf8 Procedure::to_string() const
{
	return "procedure("s + CurrentContext::GetRemoteReference(mImpl).to_string() + ")"s;
}
