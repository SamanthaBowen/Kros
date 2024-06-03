#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassPrivateImpl_hpp

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate;
}

namespace Kros::Core::detail
{
	class OpaqueClassPrivateImpl :
		public Opaque
	{
		friend OpaqueClassPrivate<void>;

		private:
			OpaqueClassPrivateImpl(OpaqueAccess access);
	};
}

#endif
