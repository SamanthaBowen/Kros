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
	namespace detail
	{
		template <typename T>
		struct DeducedTagHead { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Invalid; };

		template <>
		struct DeducedTagHead<bool> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive1Byte; };

		template <>
		struct DeducedTagHead<int8_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive1Byte; };

		template <>
		struct DeducedTagHead<int16_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive2ByteNative; };

		template <>
		struct DeducedTagHead<int32_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive4ByteNative; };

		template <>
		struct DeducedTagHead<int64_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive8ByteNative; };

		template <>
		struct DeducedTagHead<uint8_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive1Byte; };

		template <>
		struct DeducedTagHead<uint16_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive2ByteNative; };

		template <>
		struct DeducedTagHead<uint32_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive4ByteNative; };

		template <>
		struct DeducedTagHead<uint64_t> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::Primitive8ByteNative; };

		template <typename Element, size_t Length>
		struct DeducedTagHead<std::array<Element, Length>> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::ArrayWithLength8ByteNative; };

		template <typename Element>
		struct DeducedTagHead<std::vector<Element>> { static constexpr detail::EncodingTagHead value = detail::EncodingTagHead::ListWithLength8ByteNative; };

		template <typename T>
		struct Dummy
		{
			constexpr Dummy() = default;
		};
	}

	class EncodingTaggedObjectCodec;

	class RuntimeEncodedObjectCodec
	{
		friend class Codecs::EncodingTaggedObjectCodec;

		private:
			detail::EncodingTagHead mTag;
			const SymbolCodec *mSymbolCodec;

			template <typename T, typename Out>
			RuntimeEncodedObjectCodec(detail::Dummy<T> dummy, Out &out, const SymbolCodec *symbolCodec) :
				mTag(detail::DeducedTagHead<T>::value),
				mSymbolCodec(symbolCodec)
			{
				PrimitiveCodec<uint8_t>().Write(mTag, out);
			};

			template <typename T>
			RuntimeEncodedObjectCodec(detail::Dummy<T> dummy, boost::none_t out, const SymbolCodec *symbolCodec) :
				mTag(detail::DeducedTagHead<T>::value),
				mSymbolCodec(symbolCodec)
			{
			};

			template <typename T>
			static detail::Dummy<void> ElementDummy(detail::Dummy<T> dummy)
			{
				throw std::runtime_error("Object type has no valid element type.");
			}

			template <typename Element, size_t Length>
			static detail::Dummy<Element> ElementDummy(detail::Dummy<std::array<Element, Length>> dummy)
			{
				return detail::Dummy<Element>();
			}

			template <typename Element>
			static detail::Dummy<Element> ElementDummy(detail::Dummy<std::vector<Element>> dummy)
			{
				return detail::Dummy<Element>();
			}

			template <typename T>
			static auto ElementDummy()
			{
				return ElementDummy(detail::Dummy<T>());
			}

			template <typename U>
			size_t GetWriteSize(const U &obj, detail::EncodingTagHead) const;
		public:
			constexpr RuntimeEncodedObjectCodec(const RuntimeEncodedObjectCodec &rhs) = default;
			constexpr RuntimeEncodedObjectCodec(RuntimeEncodedObjectCodec &&rhs) = default;

			template <typename In>
			RuntimeEncodedObjectCodec(In &in, const SymbolCodec *symbolCodec) :
				mTag(PrimitiveCodec<uint8_t>().Read<detail::EncodingTagHead>(in)),
				mSymbolCodec(symbolCodec)
			{
			};

			RuntimeEncodedObjectCodec(detail::EncodingTagHead tag, const SymbolCodec *symbolCodec) :
				mTag(tag),
				mSymbolCodec(symbolCodec)
			{
			};

			template <typename U, typename In>
			U Read(In &in) const;

			template <typename U>
			size_t GetWriteSize(const U &obj) const
			{
				return PrimitiveCodec<uint8_t>().GetWriteSize(mTag) + GetWriteSize(obj, mTag);
			}

			template <typename U, typename Out>
			void Write(const U &obj, Out &out) const;
		private:
			template <typename Element, size_t Length>
			static constexpr size_t DeduceLength(const std::array<Element, Length> &val) { return Length; }

			template <typename Element>
			static size_t DeduceLength(const std::vector<Element> &val) { return val.size(); }

			template <typename U>
			static size_t DeduceLength(const U &val)
			{
				throw std::runtime_error("Object type is not a compatible collection type.");
			}
	};
}
}
}
}

#include "EncodingTaggedObjectCodec.hpp"
#include "ExpressionCodec.hpp"
#include "ListCodec.hpp"
#include "PrimitiveCodec.hpp"
#include "RelaxedCodec.hpp"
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
			case detail::EncodingTagHead::Invalid:
				throw std::runtime_error("Incompatible Object Type");
			case detail::EncodingTagHead::Primitive1Byte:
				return MakeRelaxed(PrimitiveCodec<uint8_t>()).Read<U>(in);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint16_t, boost::endian::order::native>()).Read<U>(in);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint32_t, boost::endian::order::native>()).Read<U>(in);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint64_t, boost::endian::order::native>()).Read<U>(in);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			{
				size_t length = PrimitiveCodec<uint8_t>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			{
				size_t length = PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			{
				size_t length = PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Read<U>(in);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<size_t>(in);
				RuntimeEncodedObjectCodec elementCodec(in, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Read<U>(in);
			}

			case detail::EncodingTagHead::ListWithLength1Byte:
				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(RuntimeEncodedObjectCodec(in, mSymbolCodec)))
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength2ByteNative:
				return
					MakeRelaxed
					(
						ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>
						(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					)
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength4ByteNative:
				return
					MakeRelaxed
					(
						ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>
						(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					)
					.Read<U>(in);
			case detail::EncodingTagHead::ListWithLength8ByteNative:
				return
					MakeRelaxed
					(
						ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>
						(RuntimeEncodedObjectCodec(in, mSymbolCodec))
					)
					.Read<U>(in);

			case detail::EncodingTagHead::Symbol:
				return MakeRelaxed(*mSymbolCodec).Read<U>(in);
				break;
			case detail::EncodingTagHead::Expression:
				return MakeRelaxed(ExpressionCodec(*mSymbolCodec)).Read<U>(in);
				break;

			case detail::EncodingTagHead::RemoteReference:
				// TODO: case detail::EncodingTagHead::RemoteReference
				throw std::logic_error("Remote Reference not yet implemented.");
				break;

			case detail::EncodingTagHead::EncodingTaggedObject:
				return EncodingTaggedObjectCodec(*mSymbolCodec).Read<U>(in);
				break;

			case detail::EncodingTagHead::TypeTaggedObject:
				// TODO: case detail::EncodingTagHead::TypeTaggedObject
				throw std::logic_error("Type Tagged Object not yet implemented.");
				break;
		}
	}

	template <typename Object>
	size_t RuntimeEncodedObjectCodec::GetWriteSize(const Object &obj, detail::EncodingTagHead tag) const
	{
		switch (tag)
		{
			case detail::EncodingTagHead::Invalid:
				throw std::runtime_error("Incompatible Object Type");
			case detail::EncodingTagHead::Primitive1Byte:
				return MakeRelaxed(PrimitiveCodec<uint8_t>()).GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint16_t, boost::endian::order::native>()).GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint32_t, boost::endian::order::native>()).GetWriteSize(obj);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint64_t, boost::endian::order::native>()).GetWriteSize(obj);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			{
				size_t length = DeduceLength(obj);
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<Object>(), boost::none, mSymbolCodec);

				return
					PrimitiveCodec<uint8_t>().GetWriteSize(length) +
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.GetWriteSize(obj);
			}
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			{
				size_t length = DeduceLength(obj);
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<Object>(), boost::none, mSymbolCodec);

				return
					PrimitiveCodec<uint16_t, boost::endian::order::native>().GetWriteSize(length) +
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.GetWriteSize(obj);
			}
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			{
				size_t length = DeduceLength(obj);
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<Object>(), boost::none, mSymbolCodec);

				return
					PrimitiveCodec<uint32_t, boost::endian::order::native>().GetWriteSize(length) +
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.GetWriteSize(obj);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = DeduceLength(obj);
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<Object>(), boost::none, mSymbolCodec);

				return
					PrimitiveCodec<uint64_t, boost::endian::order::native>().GetWriteSize(length) +
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.GetWriteSize(obj);
			}
			case detail::EncodingTagHead::ListWithLength1Byte:
				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(RuntimeEncodedObjectCodec(ElementDummy<Object>(), boost::none, mSymbolCodec)))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength2ByteNative:
				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(ElementDummy<Object>(), boost::none, mSymbolCodec)))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength4ByteNative:
				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(ElementDummy<Object>(), boost::none, mSymbolCodec)))
					.GetWriteSize(obj);
			case detail::EncodingTagHead::ListWithLength8ByteNative:
				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>(RuntimeEncodedObjectCodec(ElementDummy<Object>(), boost::none, mSymbolCodec)))
					.GetWriteSize(obj);

			case detail::EncodingTagHead::Symbol:
				return MakeRelaxed(*mSymbolCodec).GetWriteSize(obj);
				break;
			case detail::EncodingTagHead::Expression:
				return MakeRelaxed(ExpressionCodec(*mSymbolCodec)).GetWriteSize(obj);
				break;

			case detail::EncodingTagHead::RemoteReference:
				// TODO: case detail::EncodingTagHead::RemoteReference
				break;

			case detail::EncodingTagHead::EncodingTaggedObject:
				return EncodingTaggedObjectCodec(*mSymbolCodec).GetWriteSize(obj);
				break;

			case detail::EncodingTagHead::TypeTaggedObject:
				// TODO: case detail::EncodingTagHead::TypeTaggedObject
				break;
		}

		throw std::logic_error("Internal Error: Undefined Enum Value");
	}

	template <typename U, typename Out>
	void RuntimeEncodedObjectCodec::Write(const U &obj, Out &out) const
	{
		switch (mTag)
		{
			case detail::EncodingTagHead::Invalid:
				throw std::runtime_error("Incompatible Object Type");
			case detail::EncodingTagHead::Primitive1Byte:
				return MakeRelaxed(PrimitiveCodec<uint8_t>()).Write(obj, out);
			case detail::EncodingTagHead::Primitive2ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint16_t, boost::endian::order::native>()).Write(obj, out);
			case detail::EncodingTagHead::Primitive4ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint32_t, boost::endian::order::native>()).Write(obj, out);
			case detail::EncodingTagHead::Primitive8ByteNative:
				return MakeRelaxed(PrimitiveCodec<uint64_t, boost::endian::order::native>()).Write(obj, out);

			case detail::EncodingTagHead::ArrayWithLength1Byte:
			{
				size_t length = DeduceLength(obj);
				PrimitiveCodec<uint8_t>().Write(length, out);

				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ArrayWithLength2ByteNative:
			{
				size_t length = DeduceLength(obj);
				PrimitiveCodec<uint16_t, boost::endian::order::native>().Write(length, out);

				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ArrayWithLength4ByteNative:
			{
				size_t length = DeduceLength(obj);
				PrimitiveCodec<uint32_t, boost::endian::order::native>().Write(length, out);

				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ArrayWithLength8ByteNative:
			{
				size_t length = DeduceLength(obj);
				PrimitiveCodec<uint64_t, boost::endian::order::native>().Write(length, out);

				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(RuntimeLengthArrayCodec<RuntimeEncodedObjectCodec>(std::move(elementCodec), length))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ListWithLength1Byte:
			{
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint8_t>>(std::move(elementCodec)))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ListWithLength2ByteNative:
			{
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint16_t, boost::endian::order::native>>(std::move(elementCodec)))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ListWithLength4ByteNative:
			{
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint32_t, boost::endian::order::native>>(std::move(elementCodec)))
					.Write(obj, out);
			}
			case detail::EncodingTagHead::ListWithLength8ByteNative:
			{
				RuntimeEncodedObjectCodec elementCodec(ElementDummy<U>(), out, mSymbolCodec);

				return
					MakeRelaxed(ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<uint64_t, boost::endian::order::native>>(std::move(elementCodec)))
					.Write(obj, out);
			}

			case detail::EncodingTagHead::Symbol:
				return MakeRelaxed(*mSymbolCodec).Write(obj, out);
				break;
			case detail::EncodingTagHead::Expression:
				return MakeRelaxed(ExpressionCodec(*mSymbolCodec)).Write(obj, out);
				break;

			case detail::EncodingTagHead::RemoteReference:
				// TODO: case detail::EncodingTagHead::RemoteReference
				break;

			case detail::EncodingTagHead::EncodingTaggedObject:
				return EncodingTaggedObjectCodec(*mSymbolCodec).Write(obj, out);
				break;

			case detail::EncodingTagHead::TypeTaggedObject:
				// TODO: case detail::EncodingTagHead::TypeTaggedObject
				break;
		}

		// TODO: Throw exception.
	}
}
}
}
}

#endif
