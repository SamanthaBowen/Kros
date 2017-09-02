#ifndef Unicorn_Core_Symbolic_Codecs_RuntimeEncodedObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_RuntimeEncodedObjectCodec_hpp

#include <boost/none.hpp>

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

			inline constexpr RuntimeEncodedObjectCodec(const boost::none_t &in, const SymbolCodec *symbolCodec) :
				mTag(detail::EncodingTagHead::Uninitialized),
				mSymbolCodec(symbolCodec)
			{
			}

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
		private:
			static constexpr detail::EncodingTagHead DeduceTagHead(bool val);
			static constexpr size_t DeduceLength(bool val);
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
			case detail::EncodingTagHead::Uninitialized:
				throw std::logic_error("Read must have Encoding Tag Head initialized.");
			case detail::EncodingTagHead::Primitive1Byte:
				return PrimitiveCodec<uint8_t>().Read<U>(in);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<U>(in);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<U>(in);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<U>(in);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			{
				size_t length = PrimitiveCodec<uint8_t>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			{
				size_t length = PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			{
				size_t length = PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.Read<U>(in);
			}

			case detail::EncodingTagHead::ListWithLength1Byte:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength2ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength4ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength8ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>
					(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					.Read<U>(in);

			case detail::EncodingTagHead::Symbol:
				return mSymbolCodec->Read<U>(in);
				break;
			case detail::EncodingTagHead::Expression:
				return ExpressionCodec(*mSymbolCodec).Read<U>(in);
				break;

			case detail::EncodingTagHead::RemoteReference:
				// TODO: case detail::EncodingTagHead::RemoteReference
				break;

			case detail::EncodingTagHead::EncodingTaggedObject:
				// TODO: case detail::EncodingTagHead::EncodingTaggedObject
				break;

			case detail::EncodingTagHead::TypeTaggedObject:
				// TODO: case detail::EncodingTagHead::TypeTaggedObject
				break;
		}
	}

	template <typename Object>
	size_t RuntimeEncodedObjectCodec::GetWriteSize(const Object &obj) const
	{
		switch (mTag)
		{
			case detail::EncodingTagHead::Uninitialized:
				mTag = DeduceTag(obj);
				return GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive1Byte:
				return PrimitiveCodec<uint8_t>().GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return PrimitiveCodec<uint16_t, boost::endian::order::native>().GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return PrimitiveCodec<uint32_t, boost::endian::order::native>().GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return PrimitiveCodec<uint64_t, boost::endian::order::native>().GetWriteSize(obj);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = DeduceLength(obj);
				RuntimeEncodedObjectCodec elementCodec(boost::none, mSymbolCodec);

				return
					RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length)
					.GetWriteSize(obj);
			}
			case detail::EncodingTagHead::ListWithLength1Byte:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(RuntimeEncodedObjectCodec(boost::none, mSymbolCodec))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength2ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(boost::none, mSymbolCodec))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength4ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(boost::none, mSymbolCodec))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength8ByteNative:
				return
					ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(boost::none, mSymbolCodec))
					.GetWriteSize(obj);

			case detail::EncodingTagHead::Symbol:
				return mSymbolCodec->GetWriteSize(obj);
				break;
			case detail::EncodingTagHead::Expression:
				return ExpressionCodec(*mSymbolCodec).GetWriteSize(obj);
				break;

			case detail::EncodingTagHead::RemoteReference:
				// TODO: case detail::EncodingTagHead::RemoteReference
				break;

			case detail::EncodingTagHead::EncodingTaggedObject:
				// TODO: case detail::EncodingTagHead::EncodingTaggedObject
				break;

			case detail::EncodingTagHead::TypeTaggedObject:
				// TODO: case detail::EncodingTagHead::TypeTaggedObject
				break;
		}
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
