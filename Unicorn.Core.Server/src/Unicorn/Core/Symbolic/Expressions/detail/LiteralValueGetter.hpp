#ifndef Unicorn_Core_Symbolic_Expressions_detail_LiteralValueGetter_hpp
#define Unicorn_Core_Symbolic_Expressions_detail_LiteralValueGetter_hpp

#include <limits>
#include <memory>
#include <type_traits>

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/EncodingTaggedObjectCodec.hpp"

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
	template <typename T, typename Enable>
	class LiteralValueGetter
	{
		friend class Expressions::Literal;

		T operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			return operator()(formatTag, data, nullptr);
		}

		T operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			auto d = data.data();

			switch (formatTag)
			{
				case Literal::FormatTag::Null:
					return nullptr;
				case Literal::FormatTag::Unit:
					return std::make_tuple();
				case Literal::FormatTag::Bool:
					return Codecs::PrimitiveCodec<bool>().Read<T>(d);
				case Literal::FormatTag::Int8:
					return Codecs::PrimitiveCodec<int8_t>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Codecs::PrimitiveCodec<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Codecs::PrimitiveCodec<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Codecs::PrimitiveCodec<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Codecs::PrimitiveCodec<uint8_t>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Codecs::PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Codecs::PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float32:
					return Codecs::PrimitiveCodec<float, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float64:
					return Codecs::PrimitiveCodec<double, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::RemoteObject:
					// TODO: Implement Remote Object literals
					throw std::logic_error("Remote Object literals not yet implemented.");
					//return Blobs::RemoteObjectBlob().Read<T>(d);
				case Literal::FormatTag::EncodingTaggedObject:
					return Codecs::EncodingTaggedObjectCodec(context).Read<T>(d);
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
				case Literal::FormatTag::Unit:
					return nullptr;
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
				case Literal::FormatTag::EncodingTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not null.");
		}

		auto operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			return operator()(formatTag, data);
		}
	};

	template <>
	class LiteralValueGetter<boost::none_t, void>
	{
		friend class Expressions::Literal;

		boost::none_t operator()(Literal::FormatTag formatTag, const std::vector<char> &data) const
		{
			switch (formatTag)
			{
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
					return boost::none;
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
				case Literal::FormatTag::EncodingTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not a Standard.unit.");
		}

		auto operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			return operator()(formatTag, data);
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
					return Codecs::PrimitiveCodec<bool>().Read<bool>(d);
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
				case Literal::FormatTag::EncodingTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not a boolean.");
		}

		auto operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			return operator()(formatTag, data);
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
					return Codecs::PrimitiveCodec<bool>().Read<bool>(d) ? 1 : 0;
				case Literal::FormatTag::Int8:
					return Codecs::PrimitiveCodec<int8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Codecs::PrimitiveCodec<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Codecs::PrimitiveCodec<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Codecs::PrimitiveCodec<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Codecs::PrimitiveCodec<uint8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Codecs::PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Codecs::PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
				case Literal::FormatTag::Float32:
				case Literal::FormatTag::Float64:
				case Literal::FormatTag::RemoteObject:
				case Literal::FormatTag::EncodingTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not an integer.");
		}

		auto operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			return operator()(formatTag, data);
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
					return Codecs::PrimitiveCodec<bool>().Read<bool>(d) ? 1 : 0;
				case Literal::FormatTag::Int8:
					return Codecs::PrimitiveCodec<int8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int16:
					return Codecs::PrimitiveCodec<int16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int32:
					return Codecs::PrimitiveCodec<int32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Int64:
					return Codecs::PrimitiveCodec<int64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt7:
				case Literal::FormatTag::UInt8:
					return Codecs::PrimitiveCodec<uint8_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt15:
				case Literal::FormatTag::UInt16:
					return Codecs::PrimitiveCodec<uint16_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt31:
				case Literal::FormatTag::UInt32:
					return Codecs::PrimitiveCodec<uint32_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::UInt63:
				case Literal::FormatTag::UInt64:
					return Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float32:
					return Codecs::PrimitiveCodec<float, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Float64:
					return Codecs::PrimitiveCodec<double, boost::endian::order::native>().Read<T>(d);
				case Literal::FormatTag::Null:
				case Literal::FormatTag::Unit:
				case Literal::FormatTag::RemoteObject:
				case Literal::FormatTag::EncodingTaggedObject:
					;
			}

			throw std::logic_error("Literal Value is not a number.");
		}

		auto operator()(Literal::FormatTag formatTag, const std::vector<char> &data, const std::shared_ptr<Context> &context) const
		{
			return operator()(formatTag, data);
		}
	};
}
}
}
}
}

#endif
