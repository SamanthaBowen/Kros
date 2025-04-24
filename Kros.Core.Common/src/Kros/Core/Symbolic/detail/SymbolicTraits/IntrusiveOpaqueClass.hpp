#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveOpaqueClass_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveOpaqueClass_hpp

#include <type_traits>
#include <vector>

#include "Base.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueClass;

	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_assignable_v<OpaqueClass, decltype(T::symbolic_type())> and
			std::is_constructible_v<std::shared_ptr<Opaque>, T> and
			std::is_constructible_v<T, std::shared_ptr<Opaque>>
		>
	>
	{
		public:
			inline static auto GetType()
			{
				return T::symbolic_type();
			}

			// For Custom Opaque Classes
			inline static std::shared_ptr<Opaque> GetOpaque(const T& obj)
			{
				return std::shared_ptr<Opaque>(obj);
			}

			inline static T InstanceFromOpaque(std::shared_ptr<Opaque> opaque)
			{
				return T(std::move(opaque));
			}
	};
}

#endif
