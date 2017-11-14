#ifndef Unicorn_Core_Symbolic_Codecs_PrimitiveCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_PrimitiveCodec_hpp

#include <deque>
#include <vector>

#include <boost/endian/conversion.hpp>

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <typename T, boost::endian::order EncodedOrder = boost::endian::order::native, typename Enable = void>
	class PrimitiveCodec
	{
		public:
			constexpr PrimitiveCodec()
			{
			};

			template <typename U, typename In>
			auto Read(In &in) const ->
				decltype(in >> std::declval<T&>(), U(std::declval<T>()))
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
					in >> reinterpret_cast<char*>(&val)[i];

				val = boost::endian::conditional_reverse(val, EncodedOrder, boost::endian::order::native);
				return U(val);
			}

			template <typename U>
			U Read(const char *&in) const
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
					reinterpret_cast<char*>(&val)[i] = *(in++);

				val = boost::endian::conditional_reverse(val, EncodedOrder, boost::endian::order::native);
				return U(val);
			}

			static constexpr size_t GetWriteSize()
			{
				return sizeof(T);
			}

			constexpr size_t GetWriteSize(T obj) const
			{
				return GetWriteSize();
			}

			template <typename U>
			constexpr size_t GetWriteSize(U obj) const
			{
				return GetWriteSize(T(obj));
			}

			template <typename U, typename Out>
			auto Write(U obj, Out &out) const ->
				decltype(T(obj), out << char(), void())
			{
				T val = boost::endian::conditional_reverse(T(obj), boost::endian::order::native, EncodedOrder);

				for (size_t i = 0; i < sizeof(T); ++i)
					out << reinterpret_cast<char*>(&val)[i];
			}

			template <typename U>
			auto Write(U obj, std::vector<char> &out) const ->
				decltype(T(obj), void())
			{
				T val = boost::endian::conditional_reverse(T(obj), boost::endian::order::native, EncodedOrder);

				for (size_t i = 0; i < sizeof(T); ++i)
					out.push_back(reinterpret_cast<char*>(&val)[i]);
			}
	};

	template <typename T, typename Enable>
	class PrimitiveCodec<T, boost::endian::order::native, Enable>
	{
		public:
			constexpr PrimitiveCodec()
			{
			};

			template <typename U, typename In>
			auto Read(In &in) const ->
				decltype(in >> std::declval<char&>(), U(std::declval<T>()))
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
					in >> reinterpret_cast<char*>(&val)[i];

				return U(val);
			}

			template <typename U>
			U Read(const char *&in) const
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
					reinterpret_cast<char*>(&val)[i] = *(in++);

				return U(val);
			}

			template <typename U>
			U Read(std::deque<char> &in) const
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
				{
					reinterpret_cast<char*>(&val)[i] = in.front();
					in.pop_front();
				}

				return U(val);
			}

			template <typename U>
			U Read(std::deque<unsigned char> &in) const
			{
				T val;

				for (size_t i = 0; i < sizeof(T); ++i)
				{
					reinterpret_cast<unsigned char*>(&val)[i] = in.front();
					in.pop_front();
				}

				return U(val);
			}

			static constexpr size_t GetWriteSize()
			{
				return sizeof(T);
			}

			constexpr size_t GetWriteSize(T obj) const
			{
				return GetWriteSize();
			}

			template <typename U>
			constexpr auto GetWriteSize(U obj) const ->
				decltype(T(obj), size_t())
			{
				return GetWriteSize(T(obj));
			}

			template <typename U, typename Out>
			auto Write(U obj, Out &out) const ->
				decltype(T(obj), out << char(), void())
			{
				T val = T(obj);

				for (size_t i = 0; i < sizeof(T); ++i)
					out << reinterpret_cast<char*>(&val)[i];
			}

			template <typename U>
			auto Write(U obj, std::vector<char> &out) const ->
				decltype(T(obj), void())
			{
				T val = T(obj);

				for (size_t i = 0; i < sizeof(T); ++i)
					out.push_back(reinterpret_cast<char*>(&val)[i]);
			}

			template <typename U>
			auto Write(U obj, std::vector<unsigned char> &out) const ->
				decltype(T(obj), void())
			{
				T val = T(obj);

				for (size_t i = 0; i < sizeof(T); ++i)
					out.push_back(reinterpret_cast<unsigned char*>(&val)[i]);
			}

			template <typename U>
			auto Write(U obj, std::deque<char> &out) const ->
				decltype(T(obj), void())
			{
				T val = T(obj);

				for (size_t i = 0; i < sizeof(T); ++i)
					out.push_back(reinterpret_cast<char*>(&val)[i]);
			}

			template <typename U>
			auto Write(U obj, std::deque<unsigned char> &out) const ->
				decltype(T(obj), void())
			{
				T val = T(obj);

				for (size_t i = 0; i < sizeof(T); ++i)
					out.push_back(reinterpret_cast<unsigned char*>(&val)[i]);
			}
	};
}
}
}
}

#endif
