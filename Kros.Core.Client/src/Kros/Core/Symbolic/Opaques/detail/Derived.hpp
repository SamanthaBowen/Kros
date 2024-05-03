#ifndef Kros_Core_Symbolic_Opaques_detail_Derived_hpp
#define Kros_Core_Symbolic_Opaques_detail_Derived_hpp

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core::detail
{
	class OpaqueClassManager;

	template <typename T>
	class OpaqueClassAdaptorImpl;

	template <typename T>
	class Derived :
		public T
	{
		friend OpaqueClassAdaptorImpl<T>;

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
		friend OpaqueClassManager;

		private:
			inline Derived(OpaqueAccess access) :
				Opaque(std::move(access))
			{
			}
	};
}

#endif
