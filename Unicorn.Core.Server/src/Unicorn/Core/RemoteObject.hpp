#ifndef Unicorn_Core_RemoteObject_hpp
#define Unicorn_Core_RemoteObject_hpp

#include "RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
	namespace Blobs
	{
		class RemoteObjectBlob;
	}
	}

	class RemoteObject
	{
		friend class Symbolic::Blobs::RemoteObjectBlob;

		public:
			virtual ~RemoteObject();
		protected:
			RemoteObject();
		private:
			RemoteReference mRef;

			RemoteObject(RemoteReference ref);
	};
}
}

#endif
