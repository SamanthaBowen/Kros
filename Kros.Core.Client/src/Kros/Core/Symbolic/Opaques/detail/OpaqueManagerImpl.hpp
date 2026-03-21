#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueManagerImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueManagerImpl_hpp

#include <condition_variable>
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

			bool GetIsThisRuntimeProvided(const std::shared_ptr<Opaque>& opaque);
			void Provide(OpaqueAccess access);
			void Unprovide(OpaqueId id);
			void WaitWhileProviding();

			OpaqueStub UseStub(OpaqueId id);
			OpaqueAccess UseAccess(OpaqueStub stub);

			OpaqueAccess Create(OpaqueConcreteConstructor constructor);

			std::shared_ptr<Opaque> GetOpaque(OpaqueAccess access);

			void ReleaseStub(OpaqueId id);
			void ReleaseAccess(OpaqueId id);
		private:
			std::recursive_mutex mOpaquesMutex;
			std::condition_variable_any mOpaquesProvisionsStoppedCv;

			// TODO: Replace these with something like tbb::concurrent_unordered_map
			std::unordered_map<OpaqueId, std::weak_ptr<OpaqueStubImpl>> mOpaqueStubs;
			std::unordered_map<OpaqueId, std::weak_ptr<OpaqueAccessImpl>> mOpaqueAccesses;
			std::unordered_map<OpaqueId, std::weak_ptr<Opaque>> mOpaques;
			std::unordered_map<OpaqueId, std::shared_ptr<Opaque>> mOpaquesProvided;

			std::shared_ptr<OpaqueStubImpl> TryGetOpaqueStubImpl(OpaqueId id);
			std::shared_ptr<OpaqueAccessImpl> TryGetOpaqueAccessImpl(OpaqueId id);
			std::shared_ptr<Opaque> TryGetOpaque(OpaqueId id);
	};
}

#endif
