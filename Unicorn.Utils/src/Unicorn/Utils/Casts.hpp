#ifndef Unicorn_Utils_Casts_hpp
#define Unicorn_Utils_Casts_hpp

namespace Unicorn::Utils
{
	namespace detail
	{
		template <typename T>
		struct SmartExplicitCaster
		{
			constexpr SmartExplicitCaster() = default;

			template <typename U>
			constexpr T operator()(U &&obj)
			{
				return T(std::forward<U>(obj));
			}
		};

		template <typename T>
		struct SmartExplicitCaster<std::shared_ptr<T>>
		{
			constexpr SmartExplicitCaster() = default;

			template <typename U>
			constexpr std::shared_ptr<T> operator()(const std::shared_ptr<U> &obj)
			{
				return std::dynamic_pointer_cast<T>(obj);
			}

			template <typename U>
			constexpr std::shared_ptr<T> operator()(std::shared_ptr<U> &&obj)
			{
				return std::dynamic_pointer_cast<T>(std::move(obj));
			}
		};
	}

	template <typename T>
	inline T implicit_cast(T obj)
	{
		return obj;
	}

	template <typename T, typename U>
	inline std::shared_ptr<T> checked_dynamic_pointer_cast(std::shared_ptr<U> ptr)
	{
		if (auto result = std::dynamic_pointer_cast<T>(ptr))
			return result;
		else
			throw std::bad_cast();
	}

	template <typename T, typename U>
	inline T smart_explicit_cast(U &&obj)
	{
		return detail::SmartExplicitCaster<T>()(std::forward<U>(obj));
	}
}

#endif
