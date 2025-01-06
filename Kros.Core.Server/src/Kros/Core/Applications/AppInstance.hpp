#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	class Application;
	class Domain;
	class Runtime;

	namespace detail
	{
		class OpaqueManager;
	}

	class AppInstance :
		public Opaque
	{
		friend Domain;
		friend detail::OpaqueManager;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			std::shared_ptr<Domain> GetDomain() const;
			std::shared_ptr<Application> GetApplication() const;
			std::shared_ptr<Runtime> GetInitialRuntime() const;
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> GetRunningRuntimes();
			// TODO: GetSpecifiedPermissions
		private:
			std::shared_ptr<Domain> mDomain;
			std::shared_ptr<Application> mApplication;
			std::shared_ptr<Runtime> mInitialRuntime;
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

			explicit AppInstance(std::shared_ptr<Domain> domain, std::shared_ptr<Application> application);
			void Initialize();
	};
}

#include "Application.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"

#endif
