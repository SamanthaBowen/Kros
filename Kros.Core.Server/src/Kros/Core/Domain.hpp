#ifndef Kros_Core_Domain_hpp
#define Kros_Core_Domain_hpp

#include <memory>
#include <unordered_set>
#include <Kros/Utils/registry_set.hpp>
#include <Kros/Utils/registry_map.hpp>

#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include "Resources/ContentProvider.hpp"
#include "Runtimes/ManagedModuleEntry.hpp"
#include "Runtimes/RuntimeFactory.hpp"
#include "Tasks/TaskClass.hpp"

namespace Kros::Core
{
	class Application;
	class AppInstance;
	class Runtime;
	class RuntimeSetup;
	class System;

	namespace detail
	{
		class GeneralContentProvider;
	}

	class Domain :
		public virtual Opaque
	{
		friend detail::GeneralContentProvider;
		
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Domain> GetCurrent();

			std::shared_ptr<Domain> GetParent();
			std::shared_ptr<System> GetSystem();

			std::unordered_set<std::shared_ptr<Application>> GetApplications() const;
			[[nodiscard]] Utils::registration<std::shared_ptr<Application>> RegisterApplication(std::shared_ptr<Application> application);

			[[nodiscard]] const InterfaceDefinition* TryGetInterfaceDefinition(const Interface& interface) const;
			[[nodiscard]] Utils::registration<Interface> RegisterInterfaceDefinition(InterfaceDefinition interfaceDefinition);

			[[nodiscard]] std::optional<ManagedModuleEntry> TryGetModuleEntry(ManagedModuleReference ref) const;
			[[nodiscard]] Utils::registration<ManagedModuleId> RegisterModuleEntry(ManagedModuleEntry moduleEntry);

			[[nodiscard]] const ContentProvider& GetGeneralContentProvider() const;
			[[nodiscard]] Utils::registration<std::shared_ptr<ContentProvider>> RegisterContentProvider(std::shared_ptr<ContentProvider> contentProvider);

			std::unordered_set<TaskClass> GetTaskClasses() const;
			[[nodiscard]] Utils::registration<TaskClass> RegisterTaskClass(TaskClass taskClass);

			[[nodiscard]] Utils::registration<std::shared_ptr<RuntimeFactory>> RegisterRuntimeFactory(std::shared_ptr<RuntimeFactory> runtimeFactory);
			// TODO: Maybe move this to Current Context?
			std::shared_ptr<Runtime> CreateRuntime(const RuntimeSetup& runtimeSetup);

			// TODO: Make this private.
			std::shared_ptr<AppInstance> CreateAppInstance(std::shared_ptr<Application> application);
		protected:
			explicit Domain(std::shared_ptr<Domain> parent);
		private:
			std::weak_ptr<Domain> mParent;

			Utils::registry_set<std::shared_ptr<Application>> mApplications;

			Utils::registry_map<Interface, InterfaceDefinition> mInterfaceDefinitions;
			// TODO: InterfaceDefined event
			Utils::registry_map<ManagedModuleId, ManagedModuleEntry> mModuleEntries;
			Utils::registry_set<std::shared_ptr<ContentProvider>> mContentProviders;
			std::unique_ptr<ContentProvider> mContentProviderGeneral;
			Utils::registry_set<TaskClass> mTaskClasses;
			Utils::registry_set<std::shared_ptr<RuntimeFactory>> mRuntimeFactories;
	};
};

#include "System.hpp"
#include "Runtimes/Runtime.hpp"

#endif
