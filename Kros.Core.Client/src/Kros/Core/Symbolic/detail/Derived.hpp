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
			inline Derived(std::shared_ptr<OpaqueStub> stub) :
				Opaque(stub),
				T(std::move(stub))
			{
			}
	};

	template <>
	class Derived<Opaque> :
		public Opaque
	{
		friend OpaqueFactoryManager;

		private:
			inline Derived(std::shared_ptr<OpaqueStub> stub) :
				Opaque(std::move(stub))
			{
			}
	};
}

#endif
