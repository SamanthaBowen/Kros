#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveConceptClass_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveConceptClass_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class ConceptClass;

	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), ConceptClass>
		>
	>
	{
		public:
			using DirectBases = T::direct_bases;

			inline static auto GetType()
			{
				return T::symbolic_type();
			}
	};
}

#endif
