#ifndef Unicorn_Core_WrapperContext_hpp
#define Unicorn_Core_WrapperContext_hpp

#include "Context.hpp"

namespace Unicorn
{
namespace Core
{
	class WrapperContext :
		public Context
	{
		public:
			WrapperContext(const std::shared_ptr<Context> &innerContext);
			virtual ~WrapperContext() = default;

			virtual std::shared_ptr<Domain> GetDomain() override final;
			std::shared_ptr<Context> GetInnerContext();

			// Symbols
			virtual Symbolic::Symbol GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) override final;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) override final;

			// Remote Objects
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
		private:
			std::shared_ptr<Context> mInnerContext;

			// Uniques
			virtual std::shared_ptr<Symbolic::detail::UniqueImpl> GetUnique(uint64_t index) override final;
			virtual uint64_t GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique) override final;
	};
}
}

#endif
