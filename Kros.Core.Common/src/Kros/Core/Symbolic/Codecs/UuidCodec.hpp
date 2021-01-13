#ifndef Unicorn_Core_Symbolic_Codecs_UuidCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_UuidCodec_hpp

#include <array>
#include <boost/uuid/uuid.hpp>

#include "ArrayCodec.hpp"
#include "PrimitiveCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class UuidCodec
	{
		private:
			using InnerCodec = ArrayCodec<PrimitiveCodec<uint8_t>, 16>;
		public:
			constexpr UuidCodec()
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return InnerCodec().Read<boost::uuids::uuid>(in);
			}

			constexpr size_t GetWriteSize() const
			{
				return InnerCodec::GetWriteSize();
			}

			constexpr size_t GetWriteSize(const boost::uuids::uuid &obj) const
			{
				return GetWriteSize();
			}

			template <typename Out>
			void Write(const boost::uuids::uuid &obj, Out &out) const
			{
				return InnerCodec().Write(obj.data, out);
			}
	};
}
}
}
}

#endif
