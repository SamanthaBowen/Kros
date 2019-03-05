#ifndef Unicorn_Utils_Plusplus_hpp
#define Unicorn_Utils_Plusplus_hpp

#include <cstddef>
#include <string>

namespace Unicorn::Utils
{
	namespace detail
	{
		template <typename T>
		using type = T;
	}

	template <typename T>
	inline detail::type<T(&)[]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[]>(items);
	}

	template <typename T>
	inline detail::type<const T (&)[]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[]>(items);
	}

	template <size_t L, typename T>
	inline detail::type<T(&)[L]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[L]>(items);
	}

	template <size_t L, typename T>
	inline detail::type<const T (&)[L]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[L]>(items);
	}

	template <size_t L>
	inline std::string_view as_nt_string_view(const char (&str)[L])
	{
		const char *begin = (const char *)(str);
		const char *end = (const char *)(std::memchr(begin, '\0', L));
		return std::string_view(begin, end ? (end - begin) : L);
	}

	template <size_t L>
	inline std::string_view as_nt_string_view(const unsigned char (&str)[L])
	{
		const char *begin = (const char *)(str);
		const char *end = (const char *)(std::memchr(begin, '\0', L));
		return std::string_view(begin, end ? (end - begin) : L);
	}
}

#endif
