#ifndef Unicorn_Core_RemoteObject_hpp
#define Unicorn_Core_RemoteObject_hpp

#include <memory>
#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	namespace detail
	{
		class RemoteObjectManager;
	}

	class RemoteObject
	{
		friend class detail::RemoteObjectManager;

		public:
			virtual ~RemoteObject();
		protected:
			// TODO: RemoteObject(const Symbolic::Namespace &type);
			RemoteObject(RemoteReference reference);
		private:
			RemoteReference Unicorn__mReference;
	};
}
}

#endif
