#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Collections_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Collections_hpp

#include "../Serializers/Collections.hpp"
#include "Base.hpp"

namespace Kros::Core::detail
{
	template <typename Hash>
	struct SymbolicTraits<std::vector<Object, Hash>> :
		SymbolicTraitsPrimitiveImpl<std::vector<Object, Hash>, ObjectPrimitiveType::List>
	{
	};

	template <typename Hash>
	struct SymbolicTraits<std::unordered_multiset<Object, Hash>> :
		SymbolicTraitsPrimitiveImpl<std::unordered_multiset<Object, Hash>, ObjectPrimitiveType::Multiset>
	{
	};

	template <typename Compare>
	struct SymbolicTraits<std::multiset<Object, Compare>> :
		SymbolicTraitsPrimitiveImpl<std::multiset<Object, Compare>, ObjectPrimitiveType::Multiset>
	{
	};
}

#endif
