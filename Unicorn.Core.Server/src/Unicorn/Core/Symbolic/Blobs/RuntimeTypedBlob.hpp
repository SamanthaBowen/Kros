#ifndef Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_RuntimeTypedBlob_hpp

#include "ListBlob.hpp"
#include "PrimitiveBlob.hpp"
#include "RuntimeLengthArrayBlob.hpp"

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
		template <template<typename Blob> class BlobUser, typename... Args>
		void UseBlob(const Expressions::Expression *type, Args&&... args);

		template<typename BlobT>
		struct BlobReader
		{
			BlobT Blob;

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
				return detail::UseBlob<detail::BlobReader>(mType, data);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				return detail::UseBlob<detail::BlobWriteSizeGetter>(mType, obj);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				return detail::UseBlob<detail::BlobWriter>(mType, obj, out);
			}
	};

	template <template<typename Blob> class BlobUser, typename... Args>
	inline void detail::UseBlob(const Expressions::Expression *type, Args&&... args)
	{
		// TODO: Fast Expression/Symbol Lookup

		std::unordered_map<SymbolRef, std::shared_ptr<const Symbolic::Expressions::Expression>> mMap;

		if (Symbolic::Common::Standard::Bool::expression().PatternMatches(*type, mMap))
		{
			BlobUser<PrimitiveBlob<bool>>()(std::forward<Args>(args)...);
			return;
		}
		mMap.clear();

		//case Symbolic::Common::Standard::Number::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::Integer::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::UInteger::symbol.GetHalfIndex():
		//case Symbolic::Common::Standard::Floating::symbol.GetHalfIndex():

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
				BlobUser
				<
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
				>
				(
					ListBlob<PrimitiveBlob<uint64_t, boost::endian::order::native>, RuntimeTypedBlob>
					(RuntimeTypedBlob(mMap.at(elementSymbol).get()))
				)
				(std::forward<Args>(args)...);
				return;
			}
			mMap.clear();
		}

		{
			const auto &elementSymbol = Symbolic::Common::Standard::Collections::Array::Element::symbol;
			const auto &lengthSymbol = Symbolic::Common::Standard::Collections::Array::Length::symbol;
			if
			(
				Expressions::Apply
				(
					Expressions::Apply
					(
						Common::Standard::Collections::Array::expression(), Expressions::Placeholder(elementSymbol)
					),
					Expressions::Placeholder(lengthSymbol)
				).PatternMatches(*type, mMap)
			)
			{
				if (auto lengthLiteral = dynamic_cast<const Expressions::Literal *>(mMap.at(lengthSymbol).get()))
				{
					BlobUser
					<
						RuntimeLengthArrayBlob<RuntimeTypedBlob>
					>
					(RuntimeLengthArrayBlob<RuntimeTypedBlob>(RuntimeTypedBlob(mMap.at(elementSymbol).get()), lengthLiteral->Get<size_t>()))
					(std::forward<Args>(args)...);
					return;
				}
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
