#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include "RemoteObject.hpp"
#include "Symbolic/SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
	class Context
	{
		public:
			static std::shared_ptr<Context> GetCurrent();

			Context() = default;
			virtual ~Context() = default;

			virtual std::shared_ptr<Domain> GetDomain() = 0;

			virtual Symbolic::SymbolRef GetSymbol(uint64_t index) = 0;
			virtual uint64_t GetSymbolIndex(const Symbolic::SymbolRef &symbol) = 0;

			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) = 0;

			inline RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &obj)
			{
				return obj->mRef;
			}
		private:
			// Defined in System.cpp
			static std::shared_ptr<Context> gContextPtr;
	};

	inline std::shared_ptr<Context> Context::GetCurrent()
	{
		return gContextPtr;
	}
}
}

#endif
