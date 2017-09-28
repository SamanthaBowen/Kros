#ifndef Unicorn_Core_Symbolic_Codecs_Utf8Codec_hpp
#define Unicorn_Core_Symbolic_Codecs_Utf8Codec_hpp

#include <Unicorn/Utils/Text/utf.hpp>

#include "ListCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <typename LengthCodec = PrimitiveCodec<size_t>>
	class Utf8Codec
	{
		public:
			constexpr Utf8Codec()
			{
			}

			template <typename U, typename In>
			U Read(In &in) const
			{
				return U(Utils::Text::utf8(ListCodec<PrimitiveCodec<char>, PrimitiveCodec<size_t>>().Read(in)));
			}

			size_t GetWriteSize(const Utils::Text::utf8 &obj) const
			{
				return ListCodec<PrimitiveCodec<char>, PrimitiveCodec<size_t>>().GetWriteSize(static_cast<const std::string&>(obj));
			}

			template <typename Out>
			void Write(const Utils::Text::utf8 &obj, Out &out) const
			{
				return ListCodec<PrimitiveCodec<char>, PrimitiveCodec<size_t>>().Write(static_cast<const std::string&>(obj), out);
			}
	};
}
}
}
}

#endif
