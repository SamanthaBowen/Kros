#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include "RemoteObject.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
	class Session;
	class System;

	class Context
	{
		public:
			static const std::shared_ptr<Context> &GetCurrent();

			Context() = default;
			virtual ~Context() = default;

			virtual std::shared_ptr<System> GetSystem() = 0;
			virtual std::shared_ptr<Session> GetSession() = 0;
			virtual std::shared_ptr<Domain> GetDomain() = 0;

			// Symbolic
			virtual Symbolic::Symbol GetSymbol(uint64_t index) = 0;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) = 0;
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) = 0;
			RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &obj);
		private:
			// Defined in System.cpp
			static std::shared_ptr<Context> gContextPtr;
	};

	inline const std::shared_ptr<Context> &Context::GetCurrent()
	{
		return gContextPtr;
	}

	inline RemoteReference Context::GetRemoteReference(const std::shared_ptr<RemoteObject> &obj)
	{
		return obj->mRef;
	}
}
}

#include "Session.hpp"
#include "System.hpp"

#endif
