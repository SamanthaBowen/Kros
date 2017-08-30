#ifndef Unicorn_Core_Symbolic_Expressions_detail_LiteralConstructor_hpp
#define Unicorn_Core_Symbolic_Expressions_detail_LiteralConstructor_hpp

#include <limits>
#include <type_traits>

#include <boost/any.hpp>

#include "Unicorn/Core/Symbolic/Blobs/PrimitiveBlob.hpp"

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
	class LiteralConstructor;

	template <>
	class LiteralConstructor<boost::any, void>
	{
		friend class Expressions::Literal;

		template <typename Blob, typename Obj>
		static void Write(std::vector<char> &data, const Obj &obj, const Blob &blob = Blob())
		{
			data.reserve(blob.GetWriteSize(obj));
			blob.Write(obj, data);
		}

		std::pair<Literal::FormatTag, std::vector<char>> operator()(boost::any &&val) const
		{
			switch (val.type())
			{
				case typeid(std::nullptr_t):
					return LiteralConstructor<std::nullptr_t>()(nullptr);
				case typeid(bool):
					return LiteralConstructor<bool>()(any_cast<bool>(val));
				case typeid(int8_t):
					return LiteralConstructor<int8_t>()(any_cast<int8_t>(val));
				case typeid(int16_t):
					return LiteralConstructor<int16_t>()(any_cast<int16_t>(val));
				case typeid(int32_t):
					return LiteralConstructor<int32_t>()(any_cast<int32_t>(val));
				case typeid(int64_t):
					return LiteralConstructor<int64_t>()(any_cast<int64_t>(val));
				case typeid(uint8_t):
					return LiteralConstructor<uint8_t>()(any_cast<uint8_t>(val));
				case typeid(uint16_t):
					return LiteralConstructor<uint16_t>()(any_cast<uint16_t>(val));
				case typeid(uint32_t):
					return LiteralConstructor<uint32_t>()(any_cast<uint32_t>(val));
				case typeid(uint64_t):
					return LiteralConstructor<uint64_t>()(any_cast<uint64_t>(val));
				case typeid(float):
					return LiteralConstructor<float>()(any_cast<float>(val));
				case typeid(double):
					return LiteralConstructor<double>()(any_cast<double>(val));
			}

			// TODO: RemoteObject

			throw std::logic_error("Type not supported.");
		}
	};

	template <>
	class LiteralConstructor<std::nullptr_t, void>
	{
		friend class Expressions::Literal;

		std::pair<Literal::FormatTag, std::vector<char>> operator()(bool &&val) const
		{
			std::pair<Literal::FormatTag, std::vector<char>> p;

			p.first = Literal::FormatTag::Null;
			return p;
		}
	};

	template <>
	class LiteralConstructor<bool, void>
	{
		friend class Expressions::Literal;

		template <typename Blob, typename Obj>
		static void Write(std::vector<char> &data, const Obj &obj, const Blob &blob = Blob())
		{
			data.reserve(blob.GetWriteSize(obj));
			blob.Write(obj, data);
		}

		std::pair<Literal::FormatTag, std::vector<char>> operator()(bool &&val) const
		{
			std::pair<Literal::FormatTag, std::vector<char>> p;

			p.first = Literal::FormatTag::Bool;
			Write<Blobs::PrimitiveBlob<bool>>(p.second, val);
			return p;
		}
	};

	template <typename T>
	class LiteralConstructor<T, std::enable_if_t<std::is_integral<T>::value>>
	{
		friend class Expressions::Literal;

		template <typename Blob, typename Obj>
		static void Write(std::vector<char> &data, const Obj &obj, const Blob &blob = Blob())
		{
			data.reserve(blob.GetWriteSize(obj));
			blob.Write(obj, data);
		}

		std::pair<Literal::FormatTag, std::vector<char>> operator()(T &&val) const
		{
			std::pair<Literal::FormatTag, std::vector<char>> p;

			if (val < 0)
			{
				// Signed

				if (std::numeric_limits<int8_t>::lowest() <= val)
				{
					p.first = Literal::FormatTag::Int8;
					Write<Blobs::PrimitiveBlob<int8_t>>(p.second, val);
				}
				else if (std::numeric_limits<int16_t>::lowest() <= val)
				{
					p.first = Literal::FormatTag::Int16;
					Write<Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>>(p.second, val);
				}
				else if (std::numeric_limits<int32_t>::lowest() <= val)
				{
					p.first = Literal::FormatTag::Int32;
					Write<Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>>(p.second, val);
				}
				else if (std::numeric_limits<int64_t>::lowest() <= val)
				{
					p.first = Literal::FormatTag::Int64;
					Write<Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>>(p.second, val);
				}
				else
				{
					// TODO: Support Big Numbers.
					throw std::logic_error("Big Integers not supported yet.");
				}
			}
			else
			{
				// Unsigned

				if (val <= std::numeric_limits<int8_t>::max())
				{
					p.first = Literal::FormatTag::UInt7;
					Write<Blobs::PrimitiveBlob<int8_t>>(p.second, val);
				}
				else if (val <= std::numeric_limits<uint8_t>::max())
				{
					p.first = Literal::FormatTag::UInt8;
					Write<Blobs::PrimitiveBlob<uint8_t>>(p.second, val);
				}
				else if (val <= std::numeric_limits<int16_t>::max())
				{
					p.first = Literal::FormatTag::UInt15;
					Write<Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>>(p.second, val);
				}
				else if (val <= std::numeric_limits<uint16_t>::max())
				{
					p.first = Literal::FormatTag::UInt16;
					Write<Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>>(p.second, val);
				}
				else if (val <= std::numeric_limits<int32_t>::max())
				{
					p.first = Literal::FormatTag::UInt31;
					Write<Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>>(p.second, val);
				}
				else if (val <= std::numeric_limits<uint32_t>::max())
				{
					p.first = Literal::FormatTag::UInt32;
					Write<Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>>(p.second, val);
				}
				else if (val <= std::numeric_limits<int64_t>::max())
				{
					p.first = Literal::FormatTag::UInt63;
					Write<Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>>(p.second, val);
				}
				else if (val <= std::numeric_limits<uint64_t>::max())
				{
					p.first = Literal::FormatTag::UInt64;
					Write<Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>>(p.second, val);
				}
				else
				{
					// TODO: Support Big Numbers.
					throw std::logic_error("Big Integers not supported yet.");
				}
			}

			return p;
		}
	};

	template <typename T>
	class LiteralConstructor<T, std::enable_if_t<std::is_floating_point<T>::value>>
	{
		friend class Expressions::Literal;

		template <typename Blob, typename Obj>
		static void Write(std::vector<char> &data, const Obj &obj, const Blob &blob = Blob())
		{
			data.reserve(blob.GetWriteSize(obj));
			blob.Write(obj, data);
		}

		std::pair<Literal::FormatTag, std::vector<char>> operator()(T &&val) const
		{
			std::pair<Literal::FormatTag, std::vector<char>> p;

			float f32(val);
			double f64(val);

			if (floor(val) == val)
			{
				// Integer

				if (val < 0)
				{
					// Signed

					if (std::numeric_limits<int8_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int8;
						Write<Blobs::PrimitiveBlob<int8_t>>(p.second, val);
						return p;
					}
					else if (std::numeric_limits<int16_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int16;
						Write<Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (std::numeric_limits<int32_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int32;
						Write<Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (std::numeric_limits<int64_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int64;
						Write<Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else
					{
						// TODO: Support Big Numbers.
					}
				}
				else
				{
					// Unsigned

					if (val <= std::numeric_limits<int8_t>::max())
					{
						p.first = Literal::FormatTag::UInt7;
						Write<Blobs::PrimitiveBlob<int8_t>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<uint8_t>::max())
					{
						p.first = Literal::FormatTag::UInt8;
						Write<Blobs::PrimitiveBlob<uint8_t>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<int16_t>::max())
					{
						p.first = Literal::FormatTag::UInt15;
						Write<Blobs::PrimitiveBlob<int16_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<uint16_t>::max())
					{
						p.first = Literal::FormatTag::UInt16;
						Write<Blobs::PrimitiveBlob<uint16_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<int32_t>::max())
					{
						p.first = Literal::FormatTag::UInt31;
						Write<Blobs::PrimitiveBlob<int32_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<uint32_t>::max())
					{
						p.first = Literal::FormatTag::UInt32;
						Write<Blobs::PrimitiveBlob<uint32_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<int64_t>::max())
					{
						p.first = Literal::FormatTag::UInt63;
						Write<Blobs::PrimitiveBlob<int64_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else if (val <= std::numeric_limits<uint64_t>::max())
					{
						p.first = Literal::FormatTag::UInt64;
						Write<Blobs::PrimitiveBlob<uint64_t, boost::endian::order::native>>(p.second, val);
						return p;
					}
					else
					{
						// TODO: Support Big Numbers.
					}
				}
			}

			if (T(f32) == val)
			{
				p.first = Literal::FormatTag::Float32;
				Write<Blobs::PrimitiveBlob<float, boost::endian::order::native>>(p.second, val);
			}
			else if (T(f64) == val)
			{
				p.first = Literal::FormatTag::Float64;
				Write<Blobs::PrimitiveBlob<double, boost::endian::order::native>>(p.second, val);
			}
			else
			{
				// TODO: Support Big Numbers.
				throw std::logic_error("Big Floats not supported yet.");
			}

			return p;
		}
	};
}
}
}
}
}

#endif
