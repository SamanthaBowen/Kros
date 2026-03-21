#ifndef Kros_Core_Applications_AppInstance_hpp
#define Kros_Core_Applications_AppInstance_hpp

#include <future>

#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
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
		friend Runtime;
		friend detail::OpaqueManager;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<AppInstance> GetCurrent();

			~AppInstance();

			std::shared_ptr<Domain> GetDomain() const;
			std::shared_ptr<Application> GetApplication() const;

			// Runtimes
			std::shared_ptr<Runtime> GetInitialRuntime() const;
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> GetRunningRuntimes();

			// Opaques
			std::future<OpaqueProcFunc> GetNamedOpaqueProcFunc(Symbol symbol);

			// TODO: GetSpecifiedPermissions
		private:
			struct NamedOpaqueProcFuncExpectation
			{
				std::promise<OpaqueProcFunc> Promise;
				bool ValueSet;

				inline NamedOpaqueProcFuncExpectation() :
					ValueSet(false)
				{
				}
			};

			std::shared_ptr<Domain> mDomain;
			std::shared_ptr<Application> mApplication;

			// Runtimes
			std::shared_ptr<Runtime> mInitialRuntime;
			// TODO: std::unordered_set<std::shared_ptr<Runtime>> mRuntimesRunning;

			// Opaques
			std::unordered_map<OpaqueId, OpaqueStub> mOpaqueStubsUsing;
			std::unordered_map<OpaqueId, OpaqueStub> mOpaqueStubsProviding;
			std::unordered_map<OpaqueId, OpaqueAccess> mOpaqueAccessesUsing;
			std::unordered_map<Symbol, NamedOpaqueProcFuncExpectation> mNamedOpaqueProcFuncExpectations;

			explicit AppInstance(std::shared_ptr<Domain> domain, std::shared_ptr<Application> application);
			void Initialize();

			// Opaques
			// TODO: Manage separate Used Opaque lists for each runtime, but allow crossover within an App Instance.
			OpaqueId UseOpaqueStub(OpaqueStub opaqueStub);
			OpaqueId UseOpaque(OpaqueAccess opaqueAccess);
			bool GetHasUsedOpaqueStub(OpaqueId id);
			OpaqueStub GetUsedOpaqueStub(OpaqueId id);
			OpaqueAccess GetUsedOpaque(OpaqueId id);
			void Provide(OpaqueStub stub);
			void ReleaseOpaqueStub(OpaqueId id);
			void ReleaseOpaqueAccess(OpaqueId id);
			void NameOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol);
	};
}

#include "Application.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"

#endif
