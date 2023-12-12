#ifndef Kros_Core_Symbolic_detail_OpaqueManager_hpp
#define Kros_Core_Symbolic_detail_OpaqueManager_hpp

#include <memory>

#include "Kros/Core/Symbolic/OpaqueAccess.hpp"
#include "Kros/Core/Symbolic/OpaqueStub.hpp"
#include "Kros/Core/Symbolic/OpaqueId.hpp"

namespace Kros::Core
{
	class Opaque;
	class OpaqueClass;
}

namespace Kros::Core::detail
{
	class OpaqueManager
	{
		public:
			static void Provide(OpaqueStub stub);
			static void Provide(OpaqueAccess access);
			static OpaqueStub UseStub(OpaqueId id);
			static OpaqueStub UseStub(OpaqueStub stub);
			static OpaqueAccess UseAccess(OpaqueStub stub);
			static OpaqueAccess UseAccess(OpaqueAccess access);

			static std::shared_ptr<Opaque> Use(OpaqueAccess access);
			static std::shared_ptr<Opaque> Use(Opaque* obj);

			static void ReleaseStub(OpaqueId id);
			static void ReleaseAccess(OpaqueId id);
	};
}

#endif
