#ifndef Unicorn_Utils_collection_hpp
#define Unicorn_Utils_collection_hpp

namespace Unicorn
{
namespace Utils
{
	namespace detail
	{
		struct Dummy {};

		template <typename T>
		struct Requirement
		{
			using type = T;

			// Implicit Conversion
			constexpr Requirement(const Dummy &d) {}
		};

		template <typename C>
		void reserve(C &c, size_t newCapacity, ...)
		{
		}

		template <typename C>
		auto reserve(C &c, size_t newCapacity, Requirement<decltype( std::declval<C>().reserve(size_t()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.reserve(newCapacity);
		}

		template <typename C, typename I>
		auto push_back_or_insert(C &c, const I &i, Requirement<decltype( std::declval<C>().push_back(std::declval<I>()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.push_back(i);
		}

		template <typename C, typename I>
		auto push_back_or_insert(C &c, const I &i, Requirement<decltype( std::declval<C>().insert(std::declval<I>()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.insert(i);
		}
	}

	template <typename C>
	void reserve(C &c, size_t newCapacity)
	{
		detail::reserve(c, newCapacity, detail::Dummy());
	}

	template <typename C, typename I>
	void push_back_or_insert(C &c, const I &i)
	{
		detail::push_back_or_insert(c, i, detail::Dummy());
	}
}
}

#endif
