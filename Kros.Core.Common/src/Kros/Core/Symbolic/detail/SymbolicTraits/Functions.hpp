#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Functions_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Functions_hpp

#include "../Serializers/Functions.hpp"
#include "Base.hpp"

namespace Kros::Core
{
	class Procedure;
}

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Function>
	{
		static Function FromData(ObjectDataView data);
		static ObjectData ToData(const Function& obj);
	};

	template <>
	struct SymbolicTraits<Lambda> :
		SymbolicTraitsPrimitiveImpl<Lambda, ObjectPrimitiveType::Lambda>
	{
	};

	template <>
	struct SymbolicTraits<IntrinsicFunc> :
		SymbolicTraitsPrimitiveImpl<IntrinsicFunc, ObjectPrimitiveType::IntrinsicFunc>
	{
	};

	template <>
	struct SymbolicTraits<Procedure>
	{
		static Procedure FromData(ObjectDataView data);
		static ObjectData ToData(const Procedure& obj);
	};

	template <>
	struct SymbolicTraits<ReturnProc> :
		SymbolicTraitsPrimitiveImpl<ReturnProc, ObjectPrimitiveType::ReturnProc>
	{
	};
}

#endif
