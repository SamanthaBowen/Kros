#ifndef Kros_Core_Symbolic_detail_OpaqueManager_hpp
#define Kros_Core_Symbolic_detail_OpaqueManager_hpp

#include <memory>

#include "Kros/Core/Symbolic/detail/OpaqueId.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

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
			static OpaqueId GetId(Opaque* obj);
			static OpaqueClass GetClass(Opaque* obj);

			static void Provide(std::shared_ptr<Opaque> obj);
			static std::shared_ptr<OpaqueStub> UseStub(OpaqueId id);
			static std::shared_ptr<OpaqueStub> UseStub(Opaque* obj);
			static std::shared_ptr<Opaque> Use(OpaqueId id);
			static std::shared_ptr<Opaque> Use(OpaqueStub* stub);
			static std::shared_ptr<Opaque> Use(Opaque* obj);
			static void Release(OpaqueId id);
	};
}

#endif
