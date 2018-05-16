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
#include <Unicorn/Utils/poly_any.hpp>

#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/detail/Indexing.hpp"
#include "detail/RemoteObjectManager.hpp"
#include "Permissions/Permission.hpp"
#include "Permissions/PermissionSet.hpp"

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
		class Namespace;
		class Function;
		class Procedure;

		namespace detail
		{
			class UniqueImpl;
		}

		namespace Codecs
		{
			template <boost::endian::order EncodedOrder>
			class RemoteObjectCodec;

			template <boost::endian::order EncodedOrder>
			class UniqueCodec;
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
		friend class Symbolic::Namespace;
		friend class Symbolic::Function;
		friend class Symbolic::Procedure;

		template <boost::endian::order EncodedOrder>
		friend class Symbolic::Codecs::RemoteObjectCodec;

		template <boost::endian::order EncodedOrder>
		friend class Symbolic::Codecs::UniqueCodec;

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

			// Remote Objects
			detail::RemoteObjectManager mRemoteObjects;

			// Permissions
			std::unordered_set<Utils::poly_any<Permissions::Permission>> mPermissionsSpecified;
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
