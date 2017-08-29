#ifndef Unicorn_Core_Symbolic_Blobs_RemoteObjectBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RemoteObjectBlob_hpp

#include "RemoteReferenceBlob.hpp"
#include "Unicorn/Core/RemoteReference.hpp"
#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	class RemoteObjectBlob
	{
		public:
			template <typename Object>
			Object Read(const char *&data)
			{
				RemoteReference ref = RemoteReferenceBlob().Read<RemoteReference>(data);

				// TODO: Get or Create from Ref.
			}

			inline constexpr size_t GetWriteSize(const RemoteObject &obj)
			{
				// TODO: Import Object, but not here.
				return RemoteReferenceBlob().GetWriteSize(obj.mRef);
			}

			template <typename Out>
			void Write(const RemoteObject &obj, Out &out)
			{
				// TODO: Export Object, but not here.
				RemoteReferenceBlob().Write(obj.mRef, out);
			}
	};
}
}
}
}

#endif
