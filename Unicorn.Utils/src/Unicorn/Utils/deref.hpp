#ifndef Unicorn_Utils_deref_hpp
#define Unicorn_Utils_deref_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	namespace detail
	{
		template <typename T>
		struct dereferencer
		{
			static constexpr inline T &deref(T &ref)
			{
				return ref;
			}

			static constexpr inline T &&deref(T &&ref)
			{
				return std::forward<T>(ref);
			}

			static constexpr inline bool is_notnull(T &ref)
			{
				return true;
			}

			static constexpr inline bool is_notnull(T &&ref)
			{
				return true;
			}
		};

		template <typename T>
		struct dereferencer<T&>
		{
			static constexpr inline auto &deref(T &ref)
			{
				return dereferencer<T>::deref(ref);
			}

			static constexpr inline bool is_notnull(T &ref)
			{
				return dereferencer<T>::is_notnull(ref);
			}
		};

		template <typename T>
		struct dereferencer<T*>
		{
			static constexpr inline auto &deref(T *ptr)
			{
				return dereferencer<T>::deref(*ptr);
			}

			static constexpr inline bool is_notnull(T *ptr)
			{
				return ptr ? dereferencer<T>::is_notnull(*ptr) : false;
			}
		};

		template <typename T>
		struct dereferencer<T *const> :
			dereferencer<T*>
		{
		};

		template <typename T>
		struct dereferencer<std::shared_ptr<T>>
		{
			static constexpr inline auto &deref(const std::shared_ptr<T> &ptr)
			{
				return dereferencer<T>::deref(*ptr);
			}

			static constexpr inline bool is_notnull(const std::shared_ptr<T> &ptr)
			{
				return ptr ? dereferencer<T>::is_notnull(*ptr) : false;
			}
		};

		template <typename T>
		struct dereferencer<const std::shared_ptr<T>> :
			dereferencer<std::shared_ptr<T>>
		{
		};

		template <typename T>
		struct dereferencer<std::unique_ptr<T>>
		{
			static constexpr inline auto &deref(const std::unique_ptr<T> &ptr)
			{
				return dereferencer<T>::deref(*ptr);
			}

			static constexpr inline bool is_notnull(const std::unique_ptr<T> &ptr)
			{
				return ptr ? dereferencer<T>::is_notnull(*ptr) : false;
			}
		};

		template <typename T>
		struct dereferencer<const std::unique_ptr<T>> :
			dereferencer<std::unique_ptr<T>>
		{
		};
	}

	template <typename T>
	constexpr inline auto &deref(T &&obj)
	{
		return detail::dereferencer<T>::deref(std::forward<T>(obj));
	}

	template <typename T>
	constexpr inline bool is_notnull(T &&obj)
	{
		return detail::dereferencer<T>::is_notnull(std::forward<T>(obj));
	}

	template <typename T, typename U>
	constexpr inline U &try_deref(T &&ref, U &fallback)
	{
		return is_notnull(ref) ? U(deref(ref)) : fallback;
	}
}
}

#endif
