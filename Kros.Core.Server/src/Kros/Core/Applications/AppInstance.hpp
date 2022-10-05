#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"
#include "Kros/Core/Symbolic/Opaque.hpp"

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
			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			AppInstance(std::shared_ptr<Domain> domain);

			std::shared_ptr<Domain> GetDomain();
			// TODO: GetApplication
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> GetRunningRuntimes();
			// TODO: GetSpecifiedPermissions
		private:
			std::shared_ptr<Domain> mDomain;
			// TODO: std::shared_ptr<Application> mApplication;
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> mRuntimesRunning;
			std::unordered_map<detail::OpaqueId, std::shared_ptr<Opaque>> mOpaquesUsing;

			// TODO: Manage separate Used Opaque lists for each runtime, but allow crossover within an App Instance.
			detail::OpaqueId UseOpaque(std::shared_ptr<Opaque> opaque);
			std::shared_ptr<Opaque> GetUsedOpaque(detail::OpaqueId id);
			void ReleaseOpaque(detail::OpaqueId id);
	};
}

#endif
