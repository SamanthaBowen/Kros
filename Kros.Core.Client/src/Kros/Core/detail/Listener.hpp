#ifndef Kros_Core_detail_Listener_hpp
#define Kros_Core_detail_Listener_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>

namespace Kros::Core::detail
{
	class Listener
	{
		public:
			static Listener& GetInstance();

			boost::signals2::scoped_connection SubscribeInterfaceDefined
			(std::function<void(std::unique_ptr<const InterfaceDefinition>&&)> handler);
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;

			Listener();
			~Listener();
	};
}

#endif
