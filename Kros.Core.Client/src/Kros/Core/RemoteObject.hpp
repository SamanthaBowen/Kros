#ifndef Kros_Core_RemoteObject_hpp
#define Kros_Core_RemoteObject_hpp

#include <memory>
#include "Kros/Core/RemoteReference.hpp"

namespace Kros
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
			RemoteReference Kros__mReference;
	};
}
}

#endif
