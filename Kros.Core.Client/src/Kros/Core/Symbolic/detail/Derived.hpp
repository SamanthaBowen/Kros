#ifndef Kros_Core_Symbolic_detail_Derived_hpp
#define Kros_Core_Symbolic_detail_Derived_hpp

#include "Kros/Core/Symbolic/Opaque.hpp"

namespace Kros::Core::detail
{
	class OpaqueFactoryManager;

	template <typename T>
	class OpaqueFactoryImpl;

	template <typename T>
	class Derived :
		public T
	{
		friend OpaqueFactoryImpl<T>;

		private:
			inline Derived(OpaqueAccess access) :
				Opaque(access),
				T(std::move(access))
			{
			}
	};

	template <>
	class Derived<Opaque> :
		public Opaque
	{
		friend OpaqueFactoryManager;

		private:
			inline Derived(OpaqueAccess access) :
				Opaque(std::move(access))
			{
			}
	};
}

#endif
