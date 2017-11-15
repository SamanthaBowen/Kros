#ifndef Unicorn_Utils_Plusplus_hpp
#define Unicorn_Utils_Plusplus_hpp

#include <cstddef>

namespace Unicorn
{
namespace Utils
{
namespace Plusplus
{
	template <typename T>
	using type = T;

	template <typename T>
	type<T(&)[]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[]>(items);
	}

	template <typename T>
	type<const T (&)[]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[]>(items);
	}

	template <size_t L, typename T>
	type<T(&)[L]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[L]>(items);
	}

	template <size_t L, typename T>
	type<const T (&)[L]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[L]>(items);
	}
}
}
}

#endif
