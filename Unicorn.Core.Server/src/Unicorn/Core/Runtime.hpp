#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

#include <config.hpp>

#include <memory>
#include <shared_mutex>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Context.hpp"
#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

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

			// Symbolic
			virtual Symbolic::Symbol GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) override final;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) override final;
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
		protected:
			Runtime();

			void Stop();

			uint32_t GetInterfaceHalfIndex(const std::shared_ptr<Symbolic::Interface> &interface);
			uint32_t GetSymbolHalfIndex(Symbolic::Symbol symbol);

			virtual bool TryLocalEvaluateImpl(const Symbolic::Expressions::Expression &expression, Symbolic::SymbolicObject &result) = 0;
		private:
			Domain *mDomain;

			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<std::shared_ptr<Symbolic::Interface>>,
				boost::bimaps::unordered_set_of<uint32_t>
			> mInterfaces;
			std::unordered_set<std::shared_ptr<Symbolic::Interface>> mExportedInterfaces;
			std::shared_mutex mInterfacesMutex;

			void Start();
			virtual void HandleStart() = 0;
			virtual void HandleStop() = 0;

			// Symbolic
			void ImportInterface(const std::shared_ptr<Symbolic::Interface> &interface, uint32_t halfIndex);
	};
}
}

#include <Unicorn/Core/Domain.hpp>

#endif
