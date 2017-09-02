#ifndef Unicorn_Core_RemoteObject_hpp
#define Unicorn_Core_RemoteObject_hpp

#include <memory>
#include <vector>
#include "RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class Unit;

	class RemoteObject
	{
		friend class Unit;

		public:
			virtual ~RemoteObject();
		protected:
			RemoteObject();
		private:
			RemoteReference mRef;
			std::vector<std::shared_ptr<Unit>> mHosts;

			RemoteObject(RemoteReference ref);
	};
}
}

#endif
