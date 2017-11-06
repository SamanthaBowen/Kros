#ifndef Unicorn_Core_Domain_hpp
#define Unicorn_Core_Domain_hpp

#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>

#include <Unicorn/Utils/hashable_weak_ptr.hpp>
#include <Unicorn/Utils/poly.hpp>

#include "Permissions/Permission.hpp"
#include "Permissions/PermissionSet.hpp"
#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/detail/Indexing.hpp"

namespace Unicorn
{
namespace Core
{
	class Activity;
	class Context;
	class Module;
	class RemoteObject;
	class Runtime;
	class Session;
	class System;

	namespace Symbolic
	{
	namespace detail
	{
		class UniqueImpl;
	}
	}

	class Domain :
		public std::enable_shared_from_this<Domain>
	{
		friend class Core::Activity;
		friend class Core::Context;
		friend class Core::RemoteObject;
		friend class Core::Runtime;
		friend class Core::System;

		public:
			virtual ~Domain() = default;

			std::shared_ptr<Activity> GetParentActivity();
			virtual std::shared_ptr<System> GetSystem();
			virtual std::shared_ptr<Session> GetSession();
		protected:
			void AttachRuntime(std::shared_ptr<Runtime> runtime);

			virtual std::shared_ptr<Module> GetModule(const Utils::Id &id);
		private:
			enum class Status
			{
				Stopped,
				Starting,
				Started,
				Stopping
			} mCurrentStatus;

			std::mutex mCurrentStatusMutex;
			Activity *mParentActivity;
			std::unordered_set<std::shared_ptr<Runtime>> mPrimaryRuntimes;
			std::unordered_set<std::shared_ptr<Runtime>> mRunningRuntimes;
			std::shared_mutex mRunningRuntimesMutex;
			boost::signals2::signal<void()> mStopping;
			boost::signals2::signal<void()> mStopped;

			// Symbols
			std::unordered_map<Utils::Id, std::shared_ptr<Symbolic::Interface>> mInterfacesById;
			std::mutex mInterfacesMutex;

			// Uniques
			detail::Indexing<std::shared_ptr<Symbolic::detail::UniqueImpl>, uint64_t> mUsingUniques;

			// Remote Objects
			std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mHostedObjects;
			std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mUsingObjects;

			// Permissions
			std::unordered_set<Utils::poly<Permissions::Permission>> mPermissionsSpecified;
			std::optional<Permissions::PermissionSet> mPermissionsActive;

			Domain(std::unordered_set<std::shared_ptr<Runtime>> &&primaryRuntimes);

			void Start(std::shared_ptr<Activity> parentActivity);
			void Stop();

			template <typename F>
			boost::signals2::scoped_connection AddStoppingHandler(F &&func);

			template <typename F>
			boost::signals2::scoped_connection AddStoppedHandler(F &&func);

			void HandleRuntimeStopped(std::shared_ptr<Runtime> runtime);

			// Symbols
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id);
			virtual void ImportInterface(const std::shared_ptr<Symbolic::Interface> &interface);
			std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id);
			std::shared_ptr<Runtime> GetExportingRuntime(const std::shared_ptr<Symbolic::Interface> &interface);

			// Namespaces
			std::shared_ptr<Symbolic::detail::UniqueImpl> GetUnique(uint64_t index);
			uint64_t GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique);

			// Remote Objects
			std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref);
			// TODO: void HostRemoteObject(RemoteReference reference);
			std::shared_ptr<RemoteObject> GetOrCreateRemoteObjectToUse(RemoteReference ref);
			void UnhostRemoteObject(RemoteReference reference);
			void UseRemoteObject(const std::shared_ptr<RemoteObject> &remoteObject);
			void FreeRemoteObject(RemoteReference ref);
	};

	template <typename F>
	boost::signals2::scoped_connection Domain::AddStoppingHandler(F &&func)
	{
		return mStopping.connect(func);
	}

	template <typename F>
	boost::signals2::scoped_connection Domain::AddStoppedHandler(F &&func)
	{
		return mStopped.connect(func);
	}
}
}

#include "Activity.hpp"
#include "Module.hpp"
#include "Runtime.hpp"

#endif
