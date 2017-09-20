#ifndef Unicorn_Core_Symbolic_Codecs_RemoteReferenceCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RemoteReferenceCodec_hpp

#include "PrimitiveCodec.hpp"
#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class RemoteReferenceCodec
	{
		public:
			constexpr RemoteReferenceCodec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				uint64_t unit = PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<uint64_t>(in);
				uint64_t local = PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<uint64_t>(in);
				return RemoteReference(unit, local);
			}

			static constexpr size_t GetWriteSize()
			{
				return
					PrimitiveCodec<uint64_t, boost::endian::order::native>().GetWriteSize() +
					PrimitiveCodec<uint64_t, boost::endian::order::native>().GetWriteSize();
			}

			constexpr size_t GetWriteSize(RemoteReference obj) const
			{
				return GetWriteSize();
			}

			template <typename Out>
			void Write(RemoteReference obj, Out &out) const
			{
				PrimitiveCodec<uint64_t, boost::endian::order::native>().Write(obj.Domain, out);
				PrimitiveCodec<uint64_t, boost::endian::order::native>().Write(obj.LocalReference, out);
			}
	};
}
}
}
}

#endif
