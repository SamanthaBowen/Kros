#ifndef Unicorn_Core_Symbolic_Codecs_EncodingTaggedObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_EncodingTaggedObjectCodec_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class EncodingTaggedObjectCodec
	{
		public:
			constexpr EncodingTaggedObjectCodec()
			{
			};

			template <typename U, typename In>
			U Read(In &in) const;

			template <typename U>
			size_t GetWriteSize(const U &obj) const;

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const;
	};
}
}
}
}

#include "RuntimeEncodedCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <typename U, typename In>
	U EncodingTaggedObjectCodec::Read(In &in) const
	{
		return RuntimeEncodedCodec(in).Read<U>();
	}

	template <typename U>
	size_t EncodingTaggedObjectCodec::GetWriteSize(const U &obj) const
	{
		// TODO: Deduce proper tag.
	}

	template <typename U, typename Out>
	void EncodingTaggedObjectCodec::Write(const U &obj, Out &out) const
	{
		// TODO: Deduce proper tag.
	}
}
}
}
}
}

#endif
