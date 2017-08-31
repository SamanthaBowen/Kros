#ifndef Unicorn_Core_Symbolic_Codecs_RuntimeEncodedObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RuntimeEncodedObjectCodec_hpp

#include "SymbolCodec.hpp"

#include "detail/EncodingTagHead.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class RuntimeEncodedObjectCodec
	{
		private:
			detail::EncodingTagHead mTag;
			const SymbolCodec *mSymbolCodec;
		public:
			constexpr RuntimeEncodedObjectCodec(const RuntimeEncodedObjectCodec &rhs) = default;
			constexpr RuntimeEncodedObjectCodec(RuntimeEncodedObjectCodec &&rhs) = default;

			template <typename In>
			RuntimeEncodedObjectCodec(In &in, const SymbolCodec *symbolCodec) :
				mTag(PrimitiveCodec<uint8_t>().Read<detail::EncodingTagHead>(in)),
				mSymbolCodec(symbolCodec)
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

#include "EncodingTaggedObjectCodec.hpp"
#include "ExpressionCodec.hpp"
#include "ListCodec.hpp"
#include "PrimitiveCodec.hpp"
#include "RuntimeLengthArrayCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <typename U, typename In>
	U RuntimeEncodedObjectCodec::Read(In &in) const
	{
		switch (mTag)
		{
			case detail::EncodingTagHead::Primitive1Byte:
				return PrimitiveCodec<uint8_t>().Read<U>(in);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<U>(in);
			case detail::EncodingTagHead::Primitive2ByteLittle:
				return PrimitiveCodec<uint16_t, boost::endian::order::little>().Read<U>(in);
			case detail::EncodingTagHead::Primitive2ByteBig:
				return PrimitiveCodec<uint16_t, boost::endian::order::big>().Read<U>(in);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<U>(in);
			case detail::EncodingTagHead::Primitive4ByteLittle:
				return PrimitiveCodec<uint32_t, boost::endian::order::little>().Read<U>(in);
			case detail::EncodingTagHead::Primitive4ByteBig:
				return PrimitiveCodec<uint32_t, boost::endian::order::big>().Read<U>(in);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<U>(in);
			case detail::EncodingTagHead::Primitive8ByteLittle:
				return PrimitiveCodec<uint64_t, boost::endian::order::little>().Read<U>(in);
			case detail::EncodingTagHead::Primitive8ByteBig:
				return PrimitiveCodec<uint64_t, boost::endian::order::big>().Read<U>(in);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			{
				size_t length = PrimitiveCodec<uint8_t>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			{
				size_t length = PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			{
				size_t length = PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteLittle:
			{
				size_t length = PrimitiveCodec<uint64_t, boost::endian::order::little>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteBig:
			{
				size_t length = PrimitiveCodec<uint64_t, boost::endian::order::big>().Read<size_t>(in);
				RuntimeEncodedCodec elementCodec(in);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}

			case detail::EncodingTagHead::ListWithLength1Byte:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength2ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength4ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength8ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength8ByteLittle:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::little>>
					(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength8ByteBig:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::big>>
					(RuntimeEncodedObjectCodec(in))
					.Read<U>(in);

			case detail::EncodingTagHead::Symbol:
				return mSymbolCodec->Read<U>(in);
				break;
			case detail::EncodingTagHead::Expression:
				return ExpressionCodec(*mSymbolCodec).Read<U>(in);
				break;

			case RemoteReference:
				// TODO:
				break;

			case EncodingTaggedObject:
				// TODO:
				break;
		}
	}

	template <typename U>
	size_t RuntimeEncodedObjectCodec::GetWriteSize(const U &obj) const
	{

	}

	template <typename U, typename Out>
	void RuntimeEncodedObjectCodec::Write(const U &obj, Out &out) const
	{

	}
}
}
}
}

#endif
