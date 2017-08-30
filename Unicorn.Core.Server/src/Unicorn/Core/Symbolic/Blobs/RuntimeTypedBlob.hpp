#ifndef Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp

#include "ListBlob.hpp"
#include "PrimitiveBlob.hpp"
#include "RelaxedBlob.hpp"
#include "RuntimeLengthArrayBlob.hpp"
#include "TupleBlob.hpp"

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.Collections.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	template <typename TypeTaggedBlob>
	class RuntimeTypedBlob;

	namespace detail
	{
		template <typename TypeTaggedBlob, template<typename Blob> class BlobUser, typename Return, typename... Args>
		Return UseBlob(const TypeTaggedBlob *typeTaggedBlob, const Expressions::Expression *type, Args&&... args);

		template<typename U>
		struct BlobReader
		{
			template <typename BlobT>
			struct Using
			{
				RelaxedBlob<BlobT> Blob;

				Using() = default;

				Using(BlobT &&blob) :
					Blob(std::move(blob))
				{
				}

				U operator()(const char *&data)
				{
					return Blob.template Read<U>(data);
				}
			};
		};

		template<typename Object>
		struct BlobWriteSizeGetter
		{
			template <typename BlobT>
			struct Using
			{
				RelaxedBlob<BlobT> Blob;

				Using() = default;

				Using(BlobT &&blob) :
					Blob(std::move(blob))
				{
				}

				size_t operator()(const Object &obj)
				{
					return Blob.GetWriteSize(obj);
				}
			};
		};

		template <typename Object, typename Out>
		struct BlobWriter
		{
			template <typename BlobT>
			struct Using
			{
				RelaxedBlob<BlobT> Blob;

				Using() = default;

				Using(BlobT &&blob) :
					Blob(std::move(blob))
				{
				}

				void operator()(const Object &obj, Out &out)
				{
					Blob.Write(obj, out);
				}
			};
		};
	}

	template <typename TypeTaggedBlob>
	class RuntimeTypedBlob
	{
		private:
			const TypeTaggedBlob *mTypeTaggedBlob;
			const Symbolic::Expressions::Expression *mType;
		public:
			RuntimeTypedBlob(const TypeTaggedBlob *typeTaggedBlob, const Symbolic::Expressions::Expression *typeUniqueExpression) :
				mTypeTaggedBlob(typeTaggedBlob),
				mType(typeUniqueExpression)
			{
			}

			template <typename U>
			U Read(const char *&data) const
			{
				return detail::UseBlob<TypeTaggedBlob, detail::BlobReader<U>::template Using, U>(mTypeTaggedBlob, mType, data);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj) const
			{
				return detail::UseBlob<TypeTaggedBlob, detail::BlobWriteSizeGetter<Object>::template Using, size_t>(mTypeTaggedBlob, mType, obj);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out) const
			{
				return detail::UseBlob<TypeTaggedBlob, detail::BlobWriter<Object, Out>::template Using, void>(mTypeTaggedBlob, mType, obj, out);
			}
	};
}
}
}
}

#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Apply.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Placeholder.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	template <typename TypeTaggedBlob, template<typename Blob> class BlobUser, typename Return, typename... Args>
	inline Return detail::UseBlob(const TypeTaggedBlob *typeTaggedBlob, const Expressions::Expression *type, Args&&... args)
	{
		// TODO: Fast Expression/Symbol Lookup

		std::unordered_map<SymbolRef, std::shared_ptr<const Symbolic::Expressions::Expression>> mMap;

		// object
		if (Symbolic::Common::Standard::Object::expression().PatternMatches(*type, mMap))
		{
			return BlobUser<TypeTaggedBlob>(*typeTaggedBlob)(std::forward<Args>(args)...);
		}

		// bool
		if (Symbolic::Common::Standard::Bool::expression().PatternMatches(*type, mMap))
		{
			return BlobUser<PrimitiveBlob<bool>>()(std::forward<Args>(args)...);
		}
		mMap.clear();

		// int_(_Bits)
		if
		(
			Expressions::Apply
			(
				Common::Standard::Int_::expression(), Expressions::Placeholder(Common::Standard::Int_::Bits::symbol)
			).PatternMatches(*type, mMap)
		)
		{
			auto bitCount = std::dynamic_pointer_cast<const Expressions::Literal>(mMap.at(Common::Standard::Int_::Bits::symbol))->GetValue<size_t>();

			if (bitCount <= 8)
				return BlobUser<PrimitiveBlob<int8_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 16)
				return BlobUser<PrimitiveBlob<int16_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 32)
				return BlobUser<PrimitiveBlob<int32_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 64)
				return BlobUser<PrimitiveBlob<int64_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
		}
		mMap.clear();

		// uint_(_Bits)
		if
		(
			Expressions::Apply
			(
				Common::Standard::UInt_::expression(), Expressions::Placeholder(Common::Standard::UInt_::Bits::symbol)
			).PatternMatches(*type, mMap)
		)
		{
			auto bitCount = std::dynamic_pointer_cast<const Expressions::Literal>(mMap.at(Common::Standard::UInt_::Bits::symbol))->GetValue<size_t>();

			if (bitCount <= 8)
				return BlobUser<PrimitiveBlob<uint8_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 16)
				return BlobUser<PrimitiveBlob<uint16_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 32)
				return BlobUser<PrimitiveBlob<uint32_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 64)
				return BlobUser<PrimitiveBlob<uint64_t, boost::endian::order::native>>()(std::forward<Args>(args)...);
		}
		mMap.clear();

		// Float_(_Bits)
		if
		(
			Expressions::Apply
			(
				Common::Standard::Float_::expression(), Expressions::Placeholder(Common::Standard::Float_::Bits::symbol)
			).PatternMatches(*type, mMap)
		)
		{
			auto bitCount = std::dynamic_pointer_cast<const Expressions::Literal>(mMap.at(Common::Standard::Float_::Bits::symbol))->GetValue<size_t>();

			if (bitCount <= 32)
				return BlobUser<PrimitiveBlob<float, boost::endian::order::native>>()(std::forward<Args>(args)...);
			else if (bitCount <= 64)
				return BlobUser<PrimitiveBlob<double, boost::endian::order::native>>()(std::forward<Args>(args)...);
		}
		mMap.clear();

		// list(_Element)
		{
			const auto &elementSymbol = Symbolic::Common::Standard::Collections::List::Element::symbol;
			if
			(
				Expressions::Apply
				(
					Common::Standard::Collections::List::expression(), Expressions::Placeholder(elementSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				return BlobUser
				<
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob<TypeTaggedBlob>>
				>
				(
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob<TypeTaggedBlob>>
					(RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(elementSymbol).get()))
				)
				(std::forward<Args>(args)...);
			}
			mMap.clear();
		}

		// array(_Element, _Length)
		{
			const auto &elementSymbol = Symbolic::Common::Standard::Collections::Array::Element::symbol;
			const auto &lengthSymbol = Symbolic::Common::Standard::Collections::Array::Length::symbol;
			if
			(
				Expressions::CurryApply
				(
					Common::Standard::Collections::Array::expression(),
					Expressions::Placeholder(elementSymbol),
					Expressions::Placeholder(lengthSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				if (auto lengthLiteral = dynamic_cast<const Expressions::Literal *>(mMap.at(lengthSymbol).get()))
				{
					return BlobUser
					<
						RuntimeLengthArrayBlob<RuntimeTypedBlob<TypeTaggedBlob>>
					>
					(RuntimeLengthArrayBlob<RuntimeTypedBlob<TypeTaggedBlob>>(RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(elementSymbol).get()), lengthLiteral->GetValue<size_t>()))
					(std::forward<Args>(args)...);
				}
			}
			mMap.clear();
		}

		// map(_Key, _Value)
		{
			const auto &keySymbol = Symbolic::Common::Standard::Collections::Map::Key::symbol;
			const auto &valueSymbol = Symbolic::Common::Standard::Collections::Map::Value::symbol;
			if
			(
				Expressions::CurryApply
				(
					Common::Standard::Collections::Map::expression(),
					Expressions::Placeholder(keySymbol),
					Expressions::Placeholder(valueSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				auto entry = Common::Standard::Entry::Apply(*mMap.at(keySymbol), *mMap.at(valueSymbol));

				return BlobUser
				<
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob<TypeTaggedBlob>>
				>
				(
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob<TypeTaggedBlob>>
					(
						RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, &entry)
					)
				)
				(std::forward<Args>(args)...);
			}
			mMap.clear();
		}

		// entry(_KeyElement, _ValueElement)
		{
			const auto &keyElementSymbol = Symbolic::Common::Standard::Entry::KeyElement::symbol;
			const auto &valueElementSymbol = Symbolic::Common::Standard::Entry::ValueElement::symbol;
			if
			(
				Expressions::CurryApply
				(
					Common::Standard::Entry::expression(),
					Expressions::Placeholder(keyElementSymbol),
					Expressions::Placeholder(valueElementSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				return BlobUser
				<
					TupleBlob<RuntimeTypedBlob<TypeTaggedBlob>, RuntimeTypedBlob<TypeTaggedBlob>>
				>
				(
					TupleBlob<RuntimeTypedBlob<TypeTaggedBlob>, RuntimeTypedBlob<TypeTaggedBlob>>
					(
						RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(keyElementSymbol).get()),
						RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(valueElementSymbol).get())
					)
				)
				(std::forward<Args>(args)...);
			}
			mMap.clear();
		}

		// TODO: struct(_Members)
		{
			const auto &membersSymbol = Symbolic::Common::Standard::Struct::Members::symbol;
			if
			(
				Expressions::CurryApply
				(
					Common::Standard::Struct::expression(),
					Expressions::Placeholder(membersSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				// TODO: Bleh. This is all WAY too nasty.
				auto members =
					std::dynamic_pointer_cast<const Expressions::Literal>
						(mMap.at(Common::Standard::Struct::Members:symbol))
					->GetValue<std::map<SymbolRef, Expr>>();

				auto memberBlobs

				return BlobUser
				<
					TupleBlob<RuntimeTypedBlob<TypeTaggedBlob>, RuntimeTypedBlob<TypeTaggedBlob>>
				>
				(
					TupleBlob<RuntimeTypedBlob<TypeTaggedBlob>, RuntimeTypedBlob<TypeTaggedBlob>>
					(
						RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(keyElementSymbol).get()),
						RuntimeTypedBlob<TypeTaggedBlob>(typeTaggedBlob, mMap.at(valueElementSymbol).get())
					)
				)
				(std::forward<Args>(args)...);
			}
			mMap.clear();
		}

		throw std::logic_error("Object type not supported! This could be caused by either a deficiency in Core or incorrect usage by the developer.");
	}
}
}
}
}

#endif
