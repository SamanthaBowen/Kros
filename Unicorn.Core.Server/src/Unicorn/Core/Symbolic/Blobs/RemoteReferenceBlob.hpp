#ifndef Unicorn_Core_Symbolic_Blobs_RemoteReferenceBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RemoteReferenceBlob_hpp

#include "PrimitiveBlob.hpp"
#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	class RemoteReferenceBlob
	{
		public:
			template <typename Object>
			Object Read(const char *&data)
			{
				auto blob = PrimitiveBlob<uint64_t, boost::endian::order::native>();

				uint64_t unit = blob.Read<uint64_t>(data);
				uint64_t local = blob.Read<uint64_t>(data);

				return RemoteReference(unit, local);
			}

			constexpr size_t GetWriteSize() const
			{
				const auto blob = PrimitiveBlob<uint64_t, boost::endian::order::native>();

				return
					blob.GetWriteSize() + blob.GetWriteSize();
			}

			constexpr size_t GetWriteSize(const RemoteReference &obj) const
			{
				const auto blob = PrimitiveBlob<uint64_t, boost::endian::order::native>();

				return
					blob.GetWriteSize(obj.Unit) +
					blob.GetWriteSize(obj.LocalReference);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				auto blob = PrimitiveBlob<uint64_t, boost::endian::order::native>();

				blob.Write(obj.Unit, out);
				blob.Write(obj.LocalReference, out);
			}
	};
}
}
}
}

#endif
