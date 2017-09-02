#ifndef Unicorn_Core_Symbolic_Codecs_EncodingTaggedObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_EncodingTaggedObjectCodec_hpp

#include "SymbolCodec.hpp"
#include "Unicorn/Core/Context.hpp"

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
		private:
			SymbolCodec mSymbolCodec;
		public:
			inline EncodingTaggedObjectCodec(const std::shared_ptr<Context> &context) :
				mSymbolCodec(context)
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
		return RuntimeEncodedObjectCodec(in, &mSymbolCodec).template Read<U>(in);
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

#endif
