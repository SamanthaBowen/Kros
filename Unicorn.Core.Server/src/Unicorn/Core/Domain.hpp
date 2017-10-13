// This pre-guard include avoids compile errors.
#include "Context.hpp"

#ifndef Unicorn_Core_Domain_hpp
#define Unicorn_Core_Domain_hpp

#include <memory>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>

#include <Unicorn/Utils/poly.hpp>

#include "Unicorn/Core/RemoteReference.hpp"
#include "Permissions/Permission.hpp"
#include "Permissions/PermissionSet.hpp"

namespace Unicorn
{
namespace Core
{
	class Activity;
	class RemoteObject;
	class Runtime;
	class System;

	class Domain :
		public Context, public std::enable_shared_from_this<Domain>
	{
		friend class Core::Activity;
		friend class Core::RemoteObject;
		friend class Core::Runtime;
		friend class Core::System;

		public:
			virtual ~Domain() = default;

			std::shared_ptr<Activity> GetParentActivity();
			virtual std::shared_ptr<System> GetSystem() override;
			virtual std::shared_ptr<Session> GetSession() override;
			virtual std::shared_ptr<Domain> GetDomain() override final;
		protected:
			void AttachRuntime(std::shared_ptr<Runtime> runtime);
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
			std::mutex mRunningRuntimesMutex;
			boost::signals2::signal<void()> mStopping;
			boost::signals2::signal<void()> mStopped;

			std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mHostedObjects;
			std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mUsingObjects;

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

			// Symbolic
			virtual Symbolic::Symbol GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) override final;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
			// TODO: void HostRemoteObject(RemoteReference reference);
			std::shared_ptr<RemoteObject> GetOrCreateRemoteObjectToUse(RemoteReference ref);
			void UseRemoteObject(const std::shared_ptr<RemoteObject> &remoteObject);
			void UnhostRemoteObject(RemoteReference reference);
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
#include "Runtime.hpp"

#endif
