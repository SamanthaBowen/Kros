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
	constexpr inline T &deref(T *ptr)
	{
		return *ptr;
	}

	template <typename T>
	inline T &deref(const std::shared_ptr<T> &ptr)
	{
		return *ptr;
	}

	template <typename T>
	inline T &deref(const std::unique_ptr<T> &ptr)
	{
		return *ptr;
	}
}
}

#endif
