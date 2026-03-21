#ifndef Kros_Core_Symbolic_Opaques_Opaque_hpp
#define Kros_Core_Symbolic_Opaques_Opaque_hpp

#include <memory>

#include "Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp"

namespace Kros::Core
{
	class Opaque
	{
		friend OpaqueAccess;

		public:
			using direct_bases = std::tuple<>;

			Opaque(const Opaque&) = delete;

			virtual ~Opaque();
		protected:
			Opaque(OpaqueAccess access);
		private:
			OpaqueAccess __Kros_Access;
	};
}

#endif
