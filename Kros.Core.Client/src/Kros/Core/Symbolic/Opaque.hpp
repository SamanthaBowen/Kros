#ifndef Kros_Core_Symbolic_Opaque_hpp
#define Kros_Core_Symbolic_Opaque_hpp

#include <memory>

#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

namespace Kros::Core
{
	namespace detail
	{
		class OpaqueManager;
		class OpaqueClassImpl;
	}

	class Opaque
	{
		friend detail::OpaqueManager;
		friend detail::OpaqueClassImpl;

		public:
			virtual ~Opaque();
		protected:
			Opaque(std::shared_ptr<detail::OpaqueStub> stub);
		private:
			std::shared_ptr<detail::OpaqueStub> __Kros_Stub;
	};
}

#endif
