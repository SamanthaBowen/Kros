#ifndef Kros_Core_Symbolic_Opaque_hpp
#define Kros_Core_Symbolic_Opaque_hpp

#include <memory>

#include "Kros/Core/Symbolic/OpaqueAccess.hpp"

namespace Kros::Core
{
	class Opaque
	{
		friend OpaqueAccess;

		public:
			virtual ~Opaque();
		protected:
			Opaque(OpaqueAccess access);
		private:
			OpaqueAccess __Kros_Access;
	};
}

#endif
