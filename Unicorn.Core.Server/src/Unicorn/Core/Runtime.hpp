#ifndef Unicorn_Core_Runtime_hpp
#define Unicorn_Core_Runtime_hpp

#include <config.hpp>

#include <memory>
#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>

#include "Context.hpp"
#include "Symbolic/Interface.hpp"
#include "Symbolic/SymbolRef.hpp"

namespace Unicorn
{
namespace Core
{
	class Domain;

	class Runtime :
		public Context, public std::enable_shared_from_this<Runtime>
	{
		friend class Domain;

		public:
			virtual ~Runtime() = default;

			virtual std::shared_ptr<System> GetSystem() override final;
			virtual std::shared_ptr<Session> GetSession() override final;
			virtual std::shared_ptr<Domain> GetDomain() override final;

			// Symbolic
			virtual Symbolic::SymbolRef GetSymbol(uint64_t index) override final;
			virtual uint64_t GetSymbolIndex(const Symbolic::SymbolRef &symbol) override final;
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) override final;
		protected:
			Runtime();

			void Stop();
		private:
			Domain *mDomain;

			boost::bimaps::bimap
			<
				boost::bimaps::unordered_set_of<std::shared_ptr<Symbolic::Interface>>,
				boost::bimaps::unordered_set_of<uint32_t>
			> mInterfaces;

			void Start();
			virtual void HandleStart() = 0;
			virtual void HandleStop() = 0;

			// Symbolic
			void LinkInterface(const std::shared_ptr<Symbolic::Interface> &interface, uint32_t halfIndex);
	};
}
}

#include <Unicorn/Core/Domain.hpp>

#endif
