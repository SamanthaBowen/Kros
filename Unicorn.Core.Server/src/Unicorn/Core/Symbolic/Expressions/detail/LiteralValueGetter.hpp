#ifndef Unicorn_Core_Symbolic_Expressions_detail_LiteralValueGetter_hpp
#define Unicorn_Core_Symbolic_Expressions_detail_LiteralValueGetter_hpp

#include <limits>
#include <type_traits>

#include "Unicorn/Core/Symbolic/Blobs/PrimitiveBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/RemoteObjectBlob.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
namespace detail
{
	template <typename T, typename Enable = void>
	class LiteralValueGetter
	{
		friend class Expressions::Literal;

		T operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			auto d = data.data();

			switch (formatTag)
			{
				case Literal::FormatTag::Null:
					return nullptr;
				case Literal::FormatTag::Unit:
					return std::make_tuple();
				case Literal::FormatTag::Bool:
					return Blobs::PrimitiveBlob<bool>().Read<T>(d);
				case Literal::FormatTag::Int8:
					return Blobs::PrimitiveBlob<int8_t>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Blobs::PrimitiveBlob<uint8_t>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float32:
					return Blobs::PrimitiveBlob<float, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float64:
					return Blobs::PrimitiveBlob<double, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::RemoteObject:
					return Blobs::RemoteObjectBlob().Read<T>(d);
				case Literal::FormatTag::TypeTaggedObject:
					throw std::logic_error("Type Tagged Object Literals require a context.");
			}
		}
	};

	template <>
	class LiteralValueGetter<std::nullptr_t, void>
	{
		friend class Expressions::Literal;

		std::nullptr_t operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			switch (formatTag)
			{
				case Literal::FormatTag::Null:
					return nullptr;
				case Literal::FormatTag::Bool:
				case Literal::FormatTag::Unit:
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
				case Literal::FormatTag::TypeTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not null.");
		}
	};

	template <>
	class LiteralValueGetter<bool, void>
	{
		friend class Expressions::Literal;

		bool operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			auto d = data.data();

			switch (formatTag)
			{
				case Literal::FormatTag::Bool:
					return Blobs::PrimitiveBlob<bool>().Read<bool>(d);
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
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
				case Literal::FormatTag::TypeTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not a boolean.");
		}
	};

	template <typename T>
	class LiteralValueGetter<T, std::enable_if_t<std::is_integral<T>::value>>
	{
		friend class Expressions::Literal;

		T operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			auto d = data.data();

			switch (formatTag)
			{
				case Literal::FormatTag::Bool:
					return Blobs::PrimitiveBlob<bool>().Read<bool>(d) ? 1 : 0;
				case Literal::FormatTag::Int8:
					return Blobs::PrimitiveBlob<int8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Blobs::PrimitiveBlob<uint8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
				case Literal::FormatTag::Float32:
				case Literal::FormatTag::Float64:
				case Literal::FormatTag::RemoteObject:
				case Literal::FormatTag::TypeTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not an integer.");
		}
	};

	template <typename T>
	class LiteralValueGetter<T, std::enable_if_t<std::is_floating_point<T>::value>>
	{
		friend class Expressions::Literal;

		T operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			auto d = data.data();

			switch (formatTag)
			{
				case Literal::FormatTag::Bool:
					return Blobs::PrimitiveBlob<bool>().Read<bool>(d) ? 1 : 0;
				case Literal::FormatTag::Int8:
					return Blobs::PrimitiveBlob<int8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Blobs::PrimitiveBlob<uint8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float32:
					return Blobs::PrimitiveBlob<float, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float64:
					return Blobs::PrimitiveBlob<double, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
				case Literal::FormatTag::RemoteObject:
				case Literal::FormatTag::TypeTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not a number.");
		}
	};
}
}
}
}
}

#endif
