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
		private:
			using CodeUnitCodec = PrimitiveCodec<char>;
		public:
			constexpr Utf8Codec() = default;

			template <typename U, typename In>
			U Read(In &in) const
			{
				return U(ListCodec<CodeUnitCodec, LengthCodec>().template Read<Utils::Text::utf8>(in));
			}

			size_t GetWriteSize(const Utils::Text::utf8 &obj) const
			{
				return ListCodec<CodeUnitCodec, LengthCodec>().GetWriteSize(static_cast<const std::string&>(obj));
			}

			template <typename Out>
			void Write(const Utils::Text::utf8 &obj, Out &out) const
			{
				return ListCodec<CodeUnitCodec, LengthCodec>().Write(static_cast<const std::string&>(obj), out);
			}
	};

	Utf8Codec() -> Utf8Codec<PrimitiveCodec<size_t>>;
}
}
}
}

#endif
