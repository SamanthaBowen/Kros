#include "Procedure.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	using ProcedureVariant = std::variant<ReturnProc, OpaqueProc>;

	ProcedureVariant MakeProcedureVariant(Object obj)
	{
		if (obj.Is(ReturnProc::symbolic_type()))
			return (ReturnProc)obj;
		if (obj.Is(OpaqueProc::symbolic_type()))
			return (OpaqueProc)obj;
		else
		{
			cerr << "MakeProcedureVariant custom procedure types not yet implemented" << endl;
			// TODO: customprocedure
			throw bad_cast();
		}
	}
}

Procedure::Procedure(Object other) :
	mValue(MakeProcedureVariant(move(other)))
{
}

Object Procedure::Invoke() const
{
	return visit([](auto&& arg) { return arg.Invoke(); }, mValue);
}
