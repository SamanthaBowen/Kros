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
			return object_cast<ReturnProc>(obj);
		if (obj.Is(OpaqueProc::symbolic_type()))
			return object_cast<OpaqueProc>(obj);
		else
		{
			cerr << "MakeProcedureVariant custom procedure types not yet implemented" << endl;
			// TODO: customprocedure
			throw bad_cast();
		}
	}
}

Procedure SymbolicTraits<Procedure>::FromData(ObjectDataView data)
{
	// TODO: Optimize
	return MakeProcedureVariant(SymbolicTraits<Object>::FromData(data));
}

ObjectData SymbolicTraits<Procedure>::ToData(const Procedure& obj)
{
	return SymbolicTraits<Object>::ToData(obj);
}

Procedure::Procedure(ProcedureVariant value) :
	mValue(move(value))
{
}

Object Procedure::Invoke() const
{
	return visit([](auto&& arg) { return arg.Invoke(); }, mValue);
}
