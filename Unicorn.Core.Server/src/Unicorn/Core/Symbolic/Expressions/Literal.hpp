#ifndef Unicorn_Core_Symbolic_Expressions_Literal_hpp
#define Unicorn_Core_Symbolic_Expressions_Literal_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Literal final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &stream, const Literal &expression)
			{
				auto s = stream << ExpressionType::Literal << expression.mFormatTag;

				for (size_t i = 0; i < expression.mData.size(); ++i)
					s = (s << expression.mData[i]);

				return s;
			}

			template <typename Stream>
			static std::shared_ptr<Literal> deserialize(Stream &stream)
			{
				return std::make_shared<Literal>(/* TODO: */);
			}

			Literal() = delete;

			template <typename T>
			explicit Literal(const T &value);

			template <typename T>
			explicit Literal(T &&value);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Literal);

			virtual Utils::Text::utf8 ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<SymbolRef, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			template <typename T>
			T Get() const;
		private:
			enum class FormatTag :
				unsigned char
			{
				// Common Standard Values	 (0x0_)
				Null						= 0x00,
				Unit						= 0x01,

				// Booleans					 (0x1_)
				Bool						= 0x10,

				// Signed Ints				 (0x2_)
				Int8						= 0x20,
				Int16						= 0x21,
				Int32						= 0x22,
				Int64						= 0x23,

				// Unsigned Ints			 (0x3_)
				UInt8						= 0x30,
				UInt16						= 0x31,
				UInt32						= 0x32,
				UInt64						= 0x33,

				// Floats Binary			 (0x4_)
				Float32						= 0x42,
				Float64						= 0x43,

				// Floats Decimal			 (0x5_)
				// Fixed Binary				 (0x6_)
				// Fixed Decimal			 (0x7_)
				// Text						 (0x8_)

				// Remote					 (0x9_)
				RemoteObject				= 0x90,

				// Tagged					 (0xA_)
				TypeTaggedObject			= 0xA0,
			};

			FormatTag mFormatTag;
			std::vector<char> mData;
	};
}
}
}
}

#include "Unicorn/Core/Symbolic/Blobs/PrimitiveBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/RemoteObjectBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/TypeTaggedBlob.hpp"

template <typename T>
T Unicorn::Core::Symbolic::Expressions::Literal::Get() const
{
	// TODO: Throw exception if not convertable.

	switch (mFormatTag)
	{
		case Literal::FormatTag::Null:
			return nullptr;
		case Literal::FormatTag::Unit:
			return std::make_tuple();
		case Literal::FormatTag::Bool:
			return Blobs::PrimitiveBlob<bool>().Read<T>(mData.data());
		case Literal::FormatTag::Int8:
			return Blobs::PrimitiveBlob<int8_t>().Read<T>(mData.data());
		case Literal::FormatTag::Int16:
			return Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::Int32:
			return Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::Int64:
			return Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::UInt8:
			return Blobs::PrimitiveBlob<uint8_t>().Read<T>(mData.data());
		case Literal::FormatTag::UInt16:
			return Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::UInt32:
			return Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::UInt64:
			return Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::Float32:
			return Blobs::PrimitiveBlob<float, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::Float64:
			return Blobs::PrimitiveBlob<double, boost::endian::order::native>().Read<T>(mData.data());
		case Literal::FormatTag::RemoteObject:
			return Blobs::RemoteObjectBlob().Read<T>(mData.data());
		case Literal::FormatTag::TypeTaggedObject:
			return Blobs::TypeTaggedBlob().Read<T>(mData.data());
	}
}

#define Unicorn_Core_Symbolic_Expressions_Literal_hpp_1
#include "Expressions.hpp"

#endif
