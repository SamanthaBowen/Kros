#ifndef Unicorn_Core_Symbolic_Codecs_IdCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_IdCodec_hpp

#include <Unicorn/Utils/Id.hpp>

#include "TupleCodec.hpp"
#include "UuidCodec.hpp"
#include "Utf8Codec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class IdCodec
	{
		private:
			using InnerCodec = TupleCodec<UuidCodec, Utf8Codec<PrimitiveCodec<size_t>>>;
			using ArgsTuple = std::tuple<boost::uuids::uuid, Utils::Text::utf8>;
		public:
			constexpr IdCodec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				return std::make_from_tuple<Utils::Id>(InnerCodec().Read<ArgsTuple>(in));
			}

			size_t GetWriteSize(const Utils::Id &obj) const
			{
				return InnerCodec().GetWriteSize(std::tuple(obj.Uuid, obj.ReverseDomainName));
			}

			template <typename Out>
			void Write(const Utils::Id &obj, Out &out) const
			{
				return InnerCodec().Write(std::tuple(obj.Uuid, obj.ReverseDomainName), out);
			}
	};
}
}
}
}

#endif
