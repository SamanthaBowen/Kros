#ifndef Unicorn_Core_Symbolic_Expressions_detail_LiteralConstructor_hpp
#define Unicorn_Core_Symbolic_Expressions_detail_LiteralConstructor_hpp

#include <limits>
#include <type_traits>
#include <typeindex>

#include <boost/any.hpp>

#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"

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
		class LiteralConstructor;

		template <>
		class LiteralConstructor<boost::any, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			using Handler = std::pair<Literal::FormatTag, std::vector<char>>(*)(boost::any &&);

			static const std::unordered_map<std::type_index, Handler> sHandlers;

			std::pair<Literal::FormatTag, std::vector<char>> operator()(boost::any &&val) const
			{
				std::type_index type = val.type();

				if (sHandlers.count(type))
					return sHandlers.at(type)(std::move(val));

				// TODO: RemoteObject

				throw std::logic_error("Type not supported.");
			}
		};

		template <>
		class LiteralConstructor<std::nullptr_t, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			std::pair<Literal::FormatTag, std::vector<char>> operator()(std::nullptr_t &&val) const
			{
				std::pair<Literal::FormatTag, std::vector<char>> p;

				p.first = Literal::FormatTag::Null;
				return p;
			}
		};

		template <>
		class LiteralConstructor<boost::none_t, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			std::pair<Literal::FormatTag, std::vector<char>> operator()(boost::none_t val) const
			{
				std::pair<Literal::FormatTag, std::vector<char>> p;

				p.first = Literal::FormatTag::Unit;
				return p;
			}
		};

		template <>
		class LiteralConstructor<bool, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			template <typename Codec, typename Obj>
			static void Write(std::vector<char> &data, const Obj &obj, const Codec &codec = Codec())
			{
				data.reserve(codec.GetWriteSize(obj));
				codec.Write(obj, data);
			}

			std::pair<Literal::FormatTag, std::vector<char>> operator()(bool &&val) const
			{
				std::pair<Literal::FormatTag, std::vector<char>> p;

				p.first = Literal::FormatTag::Bool;
				Write<Codecs::PrimitiveCodec<bool>>(p.second, val);
				return p;
			}
		};

		template <typename T>
		class LiteralConstructor<T, std::enable_if_t<std::is_integral<T>::value>>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			template <typename Codec, typename Obj>
			static void Write(std::vector<char> &data, const Obj &obj, const Codec &codec = Codec())
			{
				data.reserve(codec.GetWriteSize(obj));
				codec.Write(obj, data);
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
						Write<Codecs::PrimitiveCodec<int8_t>>(p.second, val);
					}
					else if (std::numeric_limits<int16_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int16;
						Write<Codecs::PrimitiveCodec<int16_t, boost::endian::order::native>>(p.second, val);
					}
					else if (std::numeric_limits<int32_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int32;
						Write<Codecs::PrimitiveCodec<int32_t, boost::endian::order::native>>(p.second, val);
					}
					else if (std::numeric_limits<int64_t>::lowest() <= val)
					{
						p.first = Literal::FormatTag::Int64;
						Write<Codecs::PrimitiveCodec<int64_t, boost::endian::order::native>>(p.second, val);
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
						Write<Codecs::PrimitiveCodec<int8_t>>(p.second, val);
					}
					else if (val <= std::numeric_limits<uint8_t>::max())
					{
						p.first = Literal::FormatTag::UInt8;
						Write<Codecs::PrimitiveCodec<uint8_t>>(p.second, val);
					}
					else if (val <= std::numeric_limits<int16_t>::max())
					{
						p.first = Literal::FormatTag::UInt15;
						Write<Codecs::PrimitiveCodec<int16_t, boost::endian::order::native>>(p.second, val);
					}
					else if (val <= std::numeric_limits<uint16_t>::max())
					{
						p.first = Literal::FormatTag::UInt16;
						Write<Codecs::PrimitiveCodec<uint16_t, boost::endian::order::native>>(p.second, val);
					}
					else if (val <= std::numeric_limits<int32_t>::max())
					{
						p.first = Literal::FormatTag::UInt31;
						Write<Codecs::PrimitiveCodec<int32_t, boost::endian::order::native>>(p.second, val);
					}
					else if (val <= std::numeric_limits<uint32_t>::max())
					{
						p.first = Literal::FormatTag::UInt32;
						Write<Codecs::PrimitiveCodec<uint32_t, boost::endian::order::native>>(p.second, val);
					}
					else if (val <= std::numeric_limits<int64_t>::max())
					{
						p.first = Literal::FormatTag::UInt63;
						Write<Codecs::PrimitiveCodec<int64_t, boost::endian::order::native>>(p.second, val);
					}
					else if (val <= std::numeric_limits<uint64_t>::max())
					{
						p.first = Literal::FormatTag::UInt64;
						Write<Codecs::PrimitiveCodec<uint64_t, boost::endian::order::native>>(p.second, val);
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
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			template <typename Codec, typename Obj>
			static void Write(std::vector<char> &data, const Obj &obj, const Codec &codec = Codec())
			{
				data.reserve(codec.GetWriteSize(obj));
				codec.Write(obj, data);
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

						if (std::numeric_limits<int64_t>::lowest() <= val)
							return LiteralConstructor<int64_t>()(val);
						else
						{
							// TODO: Support Big Numbers.
						}
					}
					else
					{
						// Unsigned

						if (val <= std::numeric_limits<uint64_t>::max())
							return LiteralConstructor<uint64_t>()(val);
						else
						{
							// TODO: Support Big Numbers.
						}
					}
				}

				if (T(f32) == val)
				{
					p.first = Literal::FormatTag::Float32;
					Write<Codecs::PrimitiveCodec<float, boost::endian::order::native>>(p.second, val);
				}
				else if (T(f64) == val)
				{
					p.first = Literal::FormatTag::Float64;
					Write<Codecs::PrimitiveCodec<double, boost::endian::order::native>>(p.second, val);
				}
				else
				{
					// TODO: Support Big Numbers.
					throw std::logic_error("Big Floats not supported yet.");
				}

				return p;
			}
		};

		template <>
		class LiteralConstructor<std::type_index, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			template <typename Codec, typename Obj>
			static void Write(std::vector<char> &data, const Obj &obj, const Codec &codec = Codec())
			{
				data.reserve(codec.GetWriteSize(obj));
				codec.Write(obj, data);
			}

			std::pair<Literal::FormatTag, std::vector<char>> operator()(const std::type_index &val) const
			{
				throw std::logic_error("Standard.type is not a support literal type yet.");
			}
		};

		template <>
		class LiteralConstructor<const std::type_info &, void>
		{
			template <typename T1, typename Enable>
			friend class LiteralConstructor;

			friend class Expressions::Literal;

			std::pair<Literal::FormatTag, std::vector<char>> operator()(const std::type_info &val) const
			{
				return LiteralConstructor<std::type_index, void>()(val);
			}
		};
	}
}
}
}
}

#endif
