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
	template <boost::endian::order EncodedOrder = boost::endian::order::native>
	class RemoteReferenceCodec
	{
		private:
			using IndexCodec = PrimitiveCodec<uint64_t, EncodedOrder>;
		public:
			constexpr RemoteReferenceCodec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				uint64_t unit = IndexCodec().template Read<uint64_t>(in);
				uint64_t local = IndexCodec().template Read<uint64_t>(in);
				return RemoteReference(unit, local);
			}

			static constexpr size_t GetWriteSize()
			{
				return
					IndexCodec().GetWriteSize() +
					IndexCodec().GetWriteSize();
			}

			constexpr size_t GetWriteSize(RemoteReference obj) const
			{
				return GetWriteSize();
			}

			template <typename Out>
			void Write(RemoteReference obj, Out &out) const
			{
				IndexCodec().Write(obj.Domain, out);
				IndexCodec().Write(obj.LocalReference, out);
			}
	};
}
}
}
}

#endif
