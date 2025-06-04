#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueManagerImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueManagerImpl_hpp

#include <mutex>
#include <unordered_map>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

namespace Kros::Core::detail
{
	class OpaqueAccessImpl;
	class OpaqueStubImpl;

	class OpaqueManagerImpl
	{
		public:
			OpaqueManagerImpl();

			void Provide(OpaqueStub stub);
			void Provide(OpaqueAccess access);
			OpaqueStub UseStub(OpaqueId id);
			OpaqueAccess UseAccess(OpaqueStub stub);

			OpaqueAccess Create(OpaqueConcreteConstructor constructor);

			std::shared_ptr<Opaque> GetOpaque(OpaqueAccess access);

			void ReleaseStub(OpaqueId id);
			void ReleaseAccess(OpaqueId id);
		private:
			std::recursive_mutex mOpaquesMutex;

			// TODO: Replace these with something like tbb::concurrent_unordered_map
			std::unordered_map<OpaqueId, std::weak_ptr<OpaqueStubImpl>> mOpaqueStubs;
			std::unordered_map<OpaqueId, std::weak_ptr<OpaqueAccessImpl>> mOpaqueAccesses;
			std::unordered_map<OpaqueId, std::weak_ptr<Opaque>> mOpaques;

			std::shared_ptr<OpaqueStubImpl> TryGetOpaqueStubImpl(OpaqueId id);
			std::shared_ptr<OpaqueAccessImpl> TryGetOpaqueAccessImpl(OpaqueId id);
			std::shared_ptr<Opaque> TryGetOpaque(OpaqueId id);
	};
}

#endif
