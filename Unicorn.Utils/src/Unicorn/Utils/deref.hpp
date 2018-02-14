#ifndef Unicorn_Utils_deref_hpp
#define Unicorn_Utils_deref_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	constexpr inline T &deref(T &ref)
	{
		return ref;
	}

	template <typename T>
	constexpr inline bool is_notnull(T &ref)
	{
		return true;
	}

	template <typename T>
	constexpr inline T &&deref(T &&ref)
	{
		return ref;
	}

	template <typename T>
	constexpr inline bool is_notnull(T &&ref)
	{
		return true;
	}

	template <typename T>
	constexpr inline auto &deref(T *ptr)
	{
		return deref(*ptr);
	}

	template <typename T>
	constexpr inline bool is_notnull(T *ptr)
	{
		return ptr ? is_notnull(*ptr) : false;
	}

	template <typename T>
	inline auto &deref(const std::shared_ptr<T> &ptr)
	{
		return deref(*ptr);
	}

	template <typename T>
	inline bool is_notnull(const std::shared_ptr<T> &ptr)
	{
		return ptr ? is_notnull(*ptr) : false;
	}

	template <typename T>
	inline auto &deref(const std::unique_ptr<T> &ptr)
	{
		return deref(*ptr);
	}

	template <typename T>
	inline bool is_notnull(const std::unique_ptr<T> &ptr)
	{
		return ptr ? is_notnull(*ptr) : false;
	}

	template <typename T, typename U>
	constexpr inline U &try_deref(T ptr, U &fallback)
	{
		return is_notnull(ptr) ? deref(ptr) : fallback;
	}
}
}

#endif
