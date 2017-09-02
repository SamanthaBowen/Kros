#ifndef Unicorn_Core_Unit_hpp
#define Unicorn_Core_Unit_hpp

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include "Context.hpp"
#include "RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteObject;
	class Runtime;

	class Unit :
		Context
	{
		friend class RemoteObject;
		friend class Runtime;

		private:
			std::unordered_set<std::shared_ptr<Runtime>> mRuntimes;
			std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mHostedObjects;
			std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mUsingObjects;

			virtual Symbolic::SymbolRef GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::SymbolRef &symbol) override final;

			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
			// TODO: void HostRemoteObject(RemoteReference reference);
			void UseRemoteObject(const std::shared_ptr<RemoteObject> &remoteObject);
			void UnhostRemoteObject(RemoteReference reference);
		// HACK: Should be private.
		public:
			Unit(std::unordered_set<std::shared_ptr<Runtime>> &&runtimes);

			void Start();
	};
}
}

#include "Runtime.hpp"

#endif
