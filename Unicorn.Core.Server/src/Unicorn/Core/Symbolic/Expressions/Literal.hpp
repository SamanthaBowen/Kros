#ifndef Unicorn_Core_Symbolic_Expressions_Literal_hpp
#define Unicorn_Core_Symbolic_Expressions_Literal_hpp

#include <memory>

#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
	namespace Expressions
	{
		namespace detail
		{
			template <typename T, typename Enable = void>
			class LiteralConstructor;

			template <typename T, typename Enable = void>
			class LiteralValueGetter;
		}

		class Literal;

		class Literal final :
			public Expression
		{
			template <typename T, typename Enable>
			friend class detail::LiteralConstructor;

			template <typename T, typename Enable>
			friend class detail::LiteralValueGetter;

			private:
				template <typename Stream>
				static Stream &serialize(Stream &&stream, const Literal &expression);
			public:
				template <typename Stream>
				friend Stream &operator <<(Stream &&stream, const Literal &expression)
				{
					return serialize(std::forward<Stream>(stream), expression);
				}

				template <typename Stream>
				static std::shared_ptr<Literal> deserialize(Stream &&stream);

				Literal() = delete;

				template <typename T>
				explicit Literal(T &&value);

				template <typename T>
				explicit Literal(const T &value, const std::shared_ptr<Core::Context> &context);

				template <typename T>
				explicit Literal(T &&value, const std::shared_ptr<Core::Context> &context);

				virtual bool equals(const Expression &other) const override;
				virtual bool less_than(const Expression &other) const override;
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
				T GetValue() const;

				template <typename T>
				T GetValue(const std::shared_ptr<Core::Context> &context) const;
			private:
				// TODO: Replace with SymbolicObject mObject;

				enum class FormatTag :
					unsigned char
				{
					// Common Standard Values	 (0x0_)
					Null						= 0x00,
					Unit						= 0x01,

					// Booleans					 (0x1_)
					Bool						= 0x10,

					// Signed Ints				 (0x2_)
					Int8						= 0x21,
					Int16						= 0x23,
					Int32						= 0x25,
					Int64						= 0x27,

					// Unsigned Ints			 (0x3_)
					UInt7						= 0x30,
					UInt8						= 0x31,
					UInt15						= 0x32,
					UInt16						= 0x33,
					UInt31						= 0x34,
					UInt32						= 0x35,
					UInt63						= 0x36,
					UInt64						= 0x37,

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
					EncodingTaggedObject		= 0xA0,
				};

				FormatTag mFormatTag;
				std::vector<char> mData;

				Literal(std::pair<FormatTag, std::vector<char>> &&data);
		};
	}
	}
}
}

#define Unicorn_Core_Symbolic_Expressions_Literal_hpp_1
#include "Expressions.hpp"

#include "detail/LiteralConstructor.hpp"
#include "detail/LiteralValueGetter.hpp"
#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
//#include "Unicorn/Core/Symbolic/Blobs/RemoteObjectBlob.hpp"
//#include "Unicorn/Core/Symbolic/Blobs/SymbolBlob.hpp"
//#include "Unicorn/Core/Symbolic/Blobs/TypeTaggedBlob.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	template <typename Stream>
	Stream &Literal::serialize(Stream &&stream, const Literal &expression)
	{
		auto &s = stream << Expression::ExpressionType::Literal << (unsigned char)(expression.mFormatTag);
		size_t dataSize = expression.mData.size();

		switch (expression.mFormatTag)
		{
			case Literal::FormatTag::Null:
			case Literal::FormatTag::Unit:
			case Literal::FormatTag::Bool:
			case Literal::FormatTag::Int8:
			case Literal::FormatTag::Int16:
			case Literal::FormatTag::Int32:
			case Literal::FormatTag::Int64:
			case Literal::FormatTag::UInt7:
			case Literal::FormatTag::UInt8:
			case Literal::FormatTag::UInt15:
			case Literal::FormatTag::UInt16:
			case Literal::FormatTag::UInt31:
			case Literal::FormatTag::UInt32:
			case Literal::FormatTag::UInt63:
			case Literal::FormatTag::UInt64:
			case Literal::FormatTag::Float32:
			case Literal::FormatTag::Float64:
			case Literal::FormatTag::RemoteObject:
				break;
			case Literal::FormatTag::EncodingTaggedObject:
			{
				std::vector<char> dataSizeData;
				auto sizeCodec = Unicorn::Core::Symbolic::Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>();
				dataSizeData.reserve(sizeCodec.GetWriteSize(dataSize));
				sizeCodec.Write(dataSize, dataSizeData);

				for (size_t i = 0; i < dataSizeData.size(); ++i)
					s = (s << dataSizeData[i]);

				break;
			}
		}

		for (size_t i = 0; i < dataSize; ++i)
			s = (s << expression.mData[i]);

		return s;
	}

	template <typename Stream>
	std::shared_ptr<Literal> Literal::deserialize(Stream &&stream)
	{
		FormatTag formatTag;
		std::vector<char> data;
		size_t dataSize;

		stream >> reinterpret_cast<char &>(formatTag);

		switch (formatTag)
		{
			case Literal::FormatTag::Null:
			case Literal::FormatTag::Unit:
				dataSize = 0;
				break;
			case Literal::FormatTag::Bool:
				dataSize = 1;
				break;
			case Literal::FormatTag::Int8:
			case Literal::FormatTag::UInt7:
			case Literal::FormatTag::UInt8:
				dataSize = 1;
				break;
			case Literal::FormatTag::Int16:
			case Literal::FormatTag::UInt15:
			case Literal::FormatTag::UInt16:
				dataSize = 2;
				break;
			case Literal::FormatTag::Int32:
			case Literal::FormatTag::UInt31:
			case Literal::FormatTag::UInt32:
			case Literal::FormatTag::Float32:
				dataSize = 4;
				break;
			case Literal::FormatTag::Int64:
			case Literal::FormatTag::UInt63:
			case Literal::FormatTag::UInt64:
			case Literal::FormatTag::Float64:
				dataSize = 8;
				break;
			case Literal::FormatTag::RemoteObject:
				dataSize = 8;
				break;
			case Literal::FormatTag::EncodingTaggedObject:
			{
				std::vector<char> dataSizeData;
				dataSizeData.reserve(sizeof(uint64_t));

				for (size_t i = 0; i < sizeof(uint64_t); ++i)
				{
					char c;
					stream >> c;
					dataSizeData.push_back(c);
				}

				auto sizeCodec = Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>();
				const char *d = dataSizeData.data();
				dataSize = sizeCodec.Read<size_t>(d);
			}
		}

		data.reserve(dataSize);

		for (size_t i = 0; i < dataSize; ++i)
		{
			char c;
			stream >> c;
			data.push_back(c);
		}

		// TODO: Use make_shared
		return std::shared_ptr<Literal>(new Literal(std::make_pair(formatTag, data)));
	}

	template <typename T>
	Literal::Literal(T &&value) :
		Literal(detail::LiteralConstructor<T>()(std::move(value)))
	{
	}

	template <typename T>
	T Literal::GetValue() const
	{
		return detail::LiteralValueGetter<T>()(mFormatTag, mData);
	}

	template <typename T>
	T Literal::GetValue(const std::shared_ptr<Core::Context> &context) const
	{
		return detail::LiteralValueGetter<T>()(mFormatTag, mData, context);
	}
}
}
}
}

#endif
