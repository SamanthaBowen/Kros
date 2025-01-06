#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Types_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Types_hpp

#include "../Serializers/Types.hpp"
#include "Base.hpp"

namespace Kros::Core
{
	class ConceptClass;
	class DataClass;
	class FiatConceptClass;
	class FiatDataClass;
}

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<ConceptClass>
	{
		static ConceptClass FromData(ObjectDataView data);
		static ObjectData ToData(const ConceptClass& obj);
	};

	template <>
	struct SymbolicTraits<DataClass>
	{
		static DataClass FromData(ObjectDataView data);
		static ObjectData ToData(const DataClass& obj);
	};

	template <>
	struct SymbolicTraits<FiatConceptClass> :
		SymbolicTraitsPrimitiveImpl<FiatConceptClass, ObjectPrimitiveType::FiatConceptClass>
	{
	};

	template <>
	struct SymbolicTraits<FiatDataClass> :
		SymbolicTraitsPrimitiveImpl<FiatDataClass, ObjectPrimitiveType::FiatDataClass>
	{
	};
}

#endif
