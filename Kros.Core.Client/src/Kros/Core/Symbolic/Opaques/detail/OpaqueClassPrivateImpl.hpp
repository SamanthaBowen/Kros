#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	class OpaqueClassPrivate;
}

namespace Kros::Core::detail
{
	class OpaqueClassPrivateImpl :
		public Opaque
	{
		friend OpaqueClassPrivate;

		private:
			OpaqueClassPrivateImpl(OpaqueAccess access);
	};
}

#endif
