/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <thread>
#include <boost/thread/tss.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManagerImpl.hpp"

#include "Channel.hpp"
#include "Listener.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

using boost::thread_specific_ptr;

namespace
{
	class ThisRuntimeInstance
	{
		private:
			thread_specific_ptr<shared_ptr<Channel>> mChannelTs;
			OpaqueManagerImpl mOpaqueManager;
			unordered_map<Interface, shared_ptr<const InterfaceDefinition>> mInterfaceDefinitions;
			//thread_specific_ptr<shared_ptr<Context>> mContextTs;
		public:
			shared_ptr<Channel> GetCurrentChannel()
			{
				if (auto channel = mChannelTs.get())
					return *channel;
				else
					return nullptr;
			}

			void SetCurrentChannel(shared_ptr<Channel> channel)
			{
				if (channel)
					mChannelTs.reset(new shared_ptr<Channel>(move(channel)));
				else
					mChannelTs.reset(nullptr);
			}

			OpaqueManagerImpl& GetOpaqueManagerImpl()
			{
				return mOpaqueManager;
			}

			unordered_map<Interface, shared_ptr<const InterfaceDefinition>>& GetInterfaceDefinitions()
			{
				return mInterfaceDefinitions;
			}

			/*
			shared_ptr<Context> GetCurrentContext()
			{
				if (auto context = mContextTs.get())
					return *context;
				else
					return nullptr;
			}

			void SetCurrentContext(shared_ptr<Context> context)
			{
				if (context)
					mContextTs.reset(new shared_ptr<Context>(move(context)));
				else
					mContextTs.reset(nullptr);
			}
			*/
	};

	ThisRuntimeInstance& GetThisRuntimeInstance()
	{
		static ThisRuntimeInstance gInstance;

		return gInstance;
	}

	unordered_map<Interface, shared_ptr<const InterfaceDefinition>>& GetInterfaceDefinitions()
	{
		return GetThisRuntimeInstance().GetInterfaceDefinitions();
	}

	// HACK: This is basically a shared mutex that is recursive under very limited circumstances.
	class InterfaceDefinitionsMutex
	{
		private:
			shared_mutex mInner;
			atomic<thread::id> mUniqueLockThreadId;
			size_t mUniqueLockCount = 0;
		public:
			inline void lock()
			{
				const auto thisThreadId = this_thread::get_id();

				if (mUniqueLockThreadId == thisThreadId)
					++mUniqueLockCount;
				else
				{
					mInner.lock();
					mUniqueLockThreadId = thisThreadId;
					++mUniqueLockCount;
				}
			}

			inline bool try_lock()
			{
				const auto thisThreadId = this_thread::get_id();

				if (mUniqueLockThreadId == thisThreadId)
				{
					++mUniqueLockCount;
					return true;
				}
				else if (mInner.try_lock())
				{
					mUniqueLockThreadId = thisThreadId;
					++mUniqueLockCount;
					return true;
				}
				else
					return false;
			}

			inline void unlock()
			{
				if (mUniqueLockThreadId == this_thread::get_id())
				{
					if (--mUniqueLockCount <= 0)
						mUniqueLockThreadId = thread::id();
					
					mInner.unlock();
				}
			}

			inline void lock_shared()
			{
				if (mUniqueLockThreadId != this_thread::get_id())
					mInner.lock_shared();
			}

			inline bool try_lock_shared()
			{
				if (mUniqueLockThreadId == this_thread::get_id())
					return true;
				else
					return mInner.try_lock_shared();
			}

			inline void unlock_shared()
			{
				if (mUniqueLockThreadId != this_thread::get_id())
					mInner.unlock_shared();
			}
	};

	InterfaceDefinitionsMutex& GetInterfaceDefinitionsMutex()
	{
		static InterfaceDefinitionsMutex gInterfaceDefinitionsMutex;
		return gInterfaceDefinitionsMutex;
	}

	void SetInterfaceDefinition(shared_ptr<const InterfaceDefinition> interfaceDefinition)
	{
		auto& interfaceDefinitions = GetInterfaceDefinitions();
		auto key = interfaceDefinition->GetInterface();

		if (interfaceDefinitions.count(key))
			interfaceDefinitions.at(move(key)) = move(interfaceDefinition);
		else
			interfaceDefinitions.emplace(move(key), move(interfaceDefinition));
	}

	void HandleDelegatedEvaluation(shared_ptr<DelegatedEvaluation> delegatedEvaluation)
	{
		Object result;

		try
		{
			result = ThisContext::Evaluate(delegatedEvaluation->GetExpression());
		}
		catch (...)
		{
			//auto exceptionPtr = current_exception();

			ThisRuntime::detail::ThrowDelegatedEvaluation(/* TODO: Send Exception */);
			return;
		}

		ThisRuntime::detail::ReturnDelegatedEvaluation(move(result));
	}

	void HandleRuntimeProvidedOpaqueReleased(OpaqueId id)
	{
		ThisRuntime::detail::GetOpaqueManagerImpl().Unprovide(id);
	}

	Listener& InitListener()
	{
		static Listener gListener;

		gListener.SubscribeInterfaceDefined(&SetInterfaceDefinition);
		gListener.SubscribeDelegatedEvaluation(&HandleDelegatedEvaluation);
		gListener.SubscribeRuntimeProvidedOpaqueReleased(&HandleRuntimeProvidedOpaqueReleased);

		return gListener;
	}
}

namespace Kros::Core::ThisRuntime::detail
{
	shared_ptr<Channel> GetCurrentChannel()
	{
		auto channel = GetThisRuntimeInstance().GetCurrentChannel();

		if (!channel)
		{
			channel = make_shared<Channel>();
			GetThisRuntimeInstance().SetCurrentChannel(channel);
		}

		return channel;
	}

	OpaqueManagerImpl& GetOpaqueManagerImpl()
	{
		return GetThisRuntimeInstance().GetOpaqueManagerImpl();
	}

	OpaqueId GetOpaqueClassOpaqueId()
	{
		return GetCurrentChannel()->GetOpaqueClassOpaqueId();
	}

	OpaqueClass GetOpaqueClass(OpaqueId id)
	{
		return GetCurrentChannel()->GetOpaqueClass(id);
	}

	Object Invoke(OpaqueId opaqueProcFuncId, Object argument)
	{
		return GetCurrentChannel()->Invoke(opaqueProcFuncId, move(argument));
	}

	void ReleaseOpaqueStub(OpaqueId id)
	{
		return GetCurrentChannel()->ReleaseOpaqueStub(id);
	}

	void ReleaseOpaqueAccess(OpaqueId id)
	{
		return GetCurrentChannel()->ReleaseOpaqueAccess(id);
	}

	OpaqueAccess CreateRuntimeOpaqueProcFunc()
	{
		return GetCurrentChannel()->CreateRuntimeOpaqueProcFunc();
	}

	void NameAppInstanceOpaqueProcFunc(OpaqueId opaqueProcFuncId, Symbol symbol)
	{
		return GetCurrentChannel()->NameAppInstanceOpaqueProcFunc(opaqueProcFuncId, move(symbol));
	}

	shared_ptr<Context> GetCurrentContext()
	{
		static pid_t gTid = gettid();

		// TODO: Make this more thread safe.
		// Detect if there was a context switch.
		if (gTid != gettid())
		{
			gTid = gettid();
			//GetThisRuntimeInstance().SetCurrentContext(nullptr);
		}

		// TODO: Cache, but detect context switches.
		/*
		auto context = GetThisRuntimeInstance().GetCurrentContext();

		if (!context)
		{
			context = GetCurrentChannel()->GetContext();
			GetThisRuntimeInstance().SetCurrentContext(context);
		}
		*/

		return GetCurrentChannel()->GetContext();
	}
}

namespace Kros::Core::ThisRuntime
{
	void WaitWhileProviding()
	{
		ThisRuntime::detail::GetOpaqueManagerImpl().WaitWhileProviding();
	}
}

namespace Kros::Core::ThisAppInstance
{
	void NameOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol)
	{
		ThisRuntime::detail::NameAppInstanceOpaqueProcFunc(OpaqueAccess(opaqueProcFunc).GetId(), move(symbol));
	}
}

namespace Kros::Core::ThisDomain
{
	shared_ptr<const InterfaceDefinition> TryGetInterfaceDefinition(const Interface& interface)
	{
		auto& interfaceDefinitions = GetInterfaceDefinitions();
		shared_ptr<const InterfaceDefinition> result = nullptr;

		{
			shared_lock lk { GetInterfaceDefinitionsMutex() };

			auto iter = interfaceDefinitions.find(interface);
			if (iter != interfaceDefinitions.end())
				result = iter->second;
		}

		if (!result)
		{
			unique_lock lk { GetInterfaceDefinitionsMutex() };

			result = ThisRuntime::detail::GetCurrentChannel()->TryGetInterfaceDefinition(interface);

			if (result)
				SetInterfaceDefinition(result);
		}

		return result;
	}
}
