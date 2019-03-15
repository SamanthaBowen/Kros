#ifndef Unicorn_Utils_array_view_hpp
#define Unicorn_Utils_array_view_hpp

#include "array_proxy.hpp"

namespace Unicorn::Utils
{
	/*
		TODO:	Make array_view a type alias of array_proxy and still allow casts between array_proxy<T>
				and array_view<T> (i.e. array_proxy<const T>).
	*/

	template <typename T>
	class array_view :
		public array_proxy<const T>
	{
		public:
			constexpr array_view(const T *data, size_t size);
			constexpr array_view(const T (&data)[], size_t size);

			template <size_t L>
			constexpr array_view(const T (&data)[L]);

			template <typename U>
			constexpr array_view(const array_proxy<U> &obj);
	};

	template <typename T>
	constexpr array_view<T>::array_view(const T *data, size_t size) :
		array_proxy<const T>(data, size)
	{
	}

	template <typename T>
	constexpr array_view<T>::array_view(const T (&data)[], size_t size) :
		array_proxy<const T>(data, size)
	{
	}

	template <typename T>
	template <size_t L>
	constexpr array_view<T>::array_view(const T (&data)[L]) :
		array_proxy<const T>(data)
	{
	}

	template <typename T>
	template <typename U>
	constexpr array_view<T>::array_view(const array_proxy<U> &obj) :
		array_proxy<const T>(obj)
	{
	}
}

#endif
