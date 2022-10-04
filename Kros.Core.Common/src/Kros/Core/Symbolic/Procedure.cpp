#include "Procedure.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;

namespace
{
	using ProcedureVariant = std::variant<OpaqueProc, /* TODO: other Procedure types, */ Object>;

	ProcedureVariant MakeProcedureVariant(Object obj)
	{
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
	// TODO: other variant options
	return get<OpaqueProc>(mValue).Invoke();
}
