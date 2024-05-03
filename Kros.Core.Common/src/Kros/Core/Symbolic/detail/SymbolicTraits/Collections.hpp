#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Collections_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Collections_hpp

#include "../Serializers/Collections.hpp"
#include "Base.hpp"

namespace Kros::Core::detail
{
	template <typename Key, typename Hash>
	struct SymbolicTraits<std::vector<Key, Hash>> :
		SymbolicTraitsPrimitiveImpl<std::vector<Key, Hash>, ObjectPrimitiveType::List>
	{
	};

	template <typename Key, typename Hash>
	struct SymbolicTraits<std::unordered_multiset<Key, Hash>> :
		SymbolicTraitsPrimitiveImpl<std::unordered_multiset<Key, Hash>, ObjectPrimitiveType::Multiset>
	{
	};

	template <typename Key, typename Compare>
	struct SymbolicTraits<std::multiset<Key, Compare>> :
		SymbolicTraitsPrimitiveImpl<std::multiset<Key, Compare>, ObjectPrimitiveType::Multiset>
	{
	};
}

#endif
