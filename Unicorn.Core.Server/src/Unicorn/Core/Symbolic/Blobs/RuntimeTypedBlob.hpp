#ifndef Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp

#include "ListBlob.hpp"
#include "PrimitiveBlob.hpp"
#include "RuntimeLengthArrayBlob.hpp"
#include "TupleBlob.hpp"

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.Collections.hpp"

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
	class RuntimeTypedBlob;

	namespace detail
	{
		template <template<typename Blob> class BlobUser, typename Return, typename... Args>
		Return UseBlob(const Expressions::Expression *type, Args&&... args);

		template<typename BlobT>
		struct BlobReader
		{
			BlobT Blob;

			BlobReader() = default;

			BlobReader(BlobT &&blob) :
				Blob(std::move(blob))
			{
			}

			template <typename U>
			U operator()(char *&data)
			{
				return Blob.template Read<U>(data);
			}
		};

		template<typename BlobT>
		struct BlobWriteSizeGetter
		{
			BlobT Blob;

			BlobWriteSizeGetter() = default;

			BlobWriteSizeGetter(BlobT &&blob) :
				Blob(std::move(blob))
			{
			}

			template <typename Object>
			size_t operator()(const Object &obj)
			{
				return Blob.GetWriteSize(obj);
			}
		};

		template<typename BlobT>
		struct BlobWriter
		{
			BlobT Blob;

			BlobWriter() = default;

			BlobWriter(BlobT &&blob) :
				Blob(std::move(blob))
			{
			}

			template <typename Object, typename Out>
			void operator()(const Object &obj, Out &out)
			{
				return Blob.Write(obj, out);
			}
		};
	}

	class RuntimeTypedBlob
	{
		private:
			const Symbolic::Expressions::Expression *mType;
		public:
			RuntimeTypedBlob(const Symbolic::Expressions::Expression *typeUniqueExpression) :
				mType(typeUniqueExpression)
			{
			}

			template <typename U>
			U Read(char *&data)
			{
				return detail::UseBlob<detail::BlobReader, U>(mType, data);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				return detail::UseBlob<detail::BlobWriteSizeGetter, size_t>(mType, obj);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				return detail::UseBlob<detail::BlobWriter, void>(mType, obj, out);
			}
	};

	template <template<typename Blob> class BlobUser, typename Return, typename... Args>
	inline Return detail::UseBlob(const Expressions::Expression *type, Args&&... args)
	{
		// TODO: Fast Expression/Symbol Lookup
		// TODO: SFINAE

		/*
		std::unordered_map<SymbolRef, std::shared_ptr<const Symbolic::Expressions::Expression>> mMap;

		if (Symbolic::Common::Standard::Bool::expression().PatternMatches(*type, mMap))
		{
			return BlobUser<PrimitiveBlob<bool>>()(std::forward<Args>(args)...);
		}
		mMap.clear();

		//case Symbolic::Common::Standard::Number::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::Integer::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::UInteger::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::Floating::symbol.GetHalfIndex():

		// int_(_Bits)
		if
		(
			Expressions::Apply
			(
				Common::Standard::Int_::expression(), Expressions::Placeholder(Common::Standard::Int_::Bits::symbol)
			).PatternMatches(*type, mMap)
		)
		{
			// TODO: auto bitCount = Literal.Get<size_t>();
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
			// TODO: auto bitCount = Literal.Get<size_t>();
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
			// TODO: auto bitCount = Literal.Get<size_t>();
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
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
				>
				(
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
					(RuntimeTypedBlob(mMap.at(elementSymbol).get()))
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
						RuntimeLengthArrayBlob<RuntimeTypedBlob>
					>
					(RuntimeLengthArrayBlob<RuntimeTypedBlob>(RuntimeTypedBlob(mMap.at(elementSymbol).get()), lengthLiteral->Get<size_t>()))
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
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
				>
				(
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
					(
						RuntimeTypedBlob(&entry)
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
					TupleBlob<RuntimeTypedBlob, RuntimeTypedBlob>
				>
				(
					TupleBlob<RuntimeTypedBlob, RuntimeTypedBlob>
					(
						RuntimeTypedBlob(mMap.at(keyElementSymbol).get()),
						RuntimeTypedBlob(mMap.at(valueElementSymbol).get())
					)
				)
				(std::forward<Args>(args)...);
			}
			mMap.clear();
		}*/

		throw std::logic_error("Object type not supported! This could be caused by either a deficiency in Core or incorrect usage by the developer.");
	}
}
}
}
}

#endif
