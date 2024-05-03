#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	namespace detail
	{
		class OpaqueManager;
	}

	class AppInstance :
		public Opaque
	{
		friend detail::OpaqueManager;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			explicit AppInstance(std::shared_ptr<Domain> domain);

			std::shared_ptr<Domain> GetDomain();
			// TODO: GetApplication
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> GetRunningRuntimes();
			// TODO: GetSpecifiedPermissions
		private:
			std::shared_ptr<Domain> mDomain;
			// TODO: std::shared_ptr<Application> mApplication;
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> mRuntimesRunning;
			std::unordered_map<OpaqueId, OpaqueStub> mOpaqueStubsUsing;
			std::unordered_map<OpaqueId, OpaqueAccess> mOpaqueAccessesUsing;

			// TODO: Manage separate Used Opaque lists for each runtime, but allow crossover within an App Instance.
			OpaqueId UseOpaqueStub(OpaqueStub opaqueStub);
			OpaqueId UseOpaque(OpaqueAccess opaqueAccess);
			bool GetHasUsedOpaqueStub(OpaqueId id);
			OpaqueStub GetUsedOpaqueStub(OpaqueId id);
			OpaqueAccess GetUsedOpaque(OpaqueId id);
			void ReleaseOpaqueStub(OpaqueId id);
			void ReleaseOpaqueAccess(OpaqueId id);
	};
}

#endif
