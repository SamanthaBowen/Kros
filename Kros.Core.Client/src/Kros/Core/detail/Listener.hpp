#ifndef Kros_Core_detail_Listener_hpp
#define Kros_Core_detail_Listener_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>

namespace Kros::Core::detail
{
	class Listener
	{
		public:
			boost::signals2::scoped_connection SubscribeInterfaceDefined
			(std::function<void(std::unique_ptr<const InterfaceDefinition>&&)> handler);

			boost::signals2::scoped_connection SubscribeDelegatedEvaluation
			(std::function<void(std::shared_ptr<DelegatedEvaluation>&&)> handler);

			boost::signals2::scoped_connection SubscribeRuntimeProvidedOpaqueReleased
			(std::function<void(OpaqueId)> handler);

			Listener();
			~Listener();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif
