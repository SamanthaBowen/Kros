#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

#include <config.hpp>

#include <memory>
#include <shared_mutex>

#include "detail/Context.hpp"
#include "Unicorn/Core/detail/Indexing.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;
	class Domain;

	class Runtime :
		public Context, public std::enable_shared_from_this<Runtime>
	{
		friend class Core::Context;
		friend class Core::Domain;

		public:
			virtual ~Runtime() = default;

			virtual std::shared_ptr<Domain> GetDomain() override final;

			// Symbols
			virtual Symbolic::Symbol GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) override final;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) override final;

			// Remote Objects
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
		protected:
			Runtime();

			void Stop();

			uint32_t GetInterfaceHalfIndex(const std::shared_ptr<Symbolic::Interface> &interface);
			uint32_t GetSymbolHalfIndex(Symbolic::Symbol symbol);

			virtual bool TryLocalEvaluateImpl(const Symbolic::Expressions::Expression &expression, Symbolic::SymbolicObject &result) = 0;
		private:
			Domain *mDomain;

			// TODO: Move to Domain?
			detail::Indexing<std::shared_ptr<Symbolic::Interface>, uint32_t> mInterfacesIndexed;
			std::unordered_set<std::shared_ptr<Symbolic::Interface>> mExportedInterfaces;
			std::shared_mutex mInterfacesMutex;

			void Start();
			virtual void HandleStart() = 0;
			virtual void HandleStop() = 0;

			// Symbols
			void ImportInterface(const std::shared_ptr<Symbolic::Interface> &interface, uint32_t halfIndex);

			// Uniques
			virtual std::shared_ptr<Symbolic::detail::UniqueImpl> GetUnique(uint64_t index) override final;
			virtual uint64_t GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique) override final;
	};
}
}

#include "Context.hpp"
#include "Domain.hpp"
#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

#endif
