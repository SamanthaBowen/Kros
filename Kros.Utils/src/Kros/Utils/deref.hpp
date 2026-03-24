/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_deref_hpp
#define Kros_Utils_deref_hpp

#include <memory>
#include <optional>
#include <type_traits>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T, typename Enabled = void>
		struct dereferencer
		{
			static constexpr inline T &deref(T &ref)	{ return ref; }
			static constexpr inline T &&deref(T &&ref)	{ return std::forward<T>(ref); }

			static constexpr inline bool is_notnull(T &ref)		{ return true; }
			static constexpr inline bool is_notnull(T &&ref)	{ return true; }
		};

		template <typename T>
		struct dereferencer<T&, void>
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
		struct dereferencer<T*, void>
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
		struct dereferencer<T *const, void> :
			dereferencer<T*>
		{
		};

		template <typename T>
		struct dereferencer<std::shared_ptr<T>, void>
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
		struct dereferencer<const std::shared_ptr<T>, void> :
			dereferencer<std::shared_ptr<T>>
		{
		};

		template <typename T>
		struct dereferencer<std::unique_ptr<T>, void>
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
		struct dereferencer<const std::unique_ptr<T>, void> :
			dereferencer<std::unique_ptr<T>>
		{
		};

		template <typename T>
		struct dereferencer<std::optional<T>, void>
		{
			static constexpr inline auto &deref(const std::optional<T> &opt)
			{
				return dereferencer<T>::deref(*opt);
			}

			static constexpr inline bool is_notnull(const std::optional<T> &opt)
			{
				return opt ? dereferencer<T>::is_notnull(*opt) : false;
			}
		};

		template <typename T>
		struct dereferencer<const std::optional<T>, void> :
			dereferencer<std::optional<T>>
		{
		};

		template <typename T>
		struct dereferencer<T, std::void_t<decltype(*std::declval<T>())>>
		{
			static constexpr inline auto &deref(const T &ptr)
			{
				return dereferencer<decltype(*ptr)>::deref(*ptr);
			}

			static constexpr inline bool is_notnull(const T &ptr)
			{
				return ptr ? dereferencer<decltype(*ptr)>::is_notnull(*ptr) : false;
			}
		};
	}

	/*!
		\brief Dereference an object, but only if necessary.

		If the argument is a raw pointer or smart pointer, the result will be a reference to the pointed object.
		Otherwise, the argument will be returned as is.

		\return The dereferenced object when obj is a pointer, the object itself when obj is not a pointer.
	*/
	template <typename T>
	constexpr inline auto &&deref(T &&obj)
	{
		return detail::dereferencer<T>::deref(std::forward<T>(obj));
	}

	/*!
		\brief If obj either not a pointer or not null.

		If the argument is a raw pointer or smart pointer, the result will be if the pointer is not null.
		Otherwise, true will be returned.

		\return If obj is not nullptr when obj is a pointer, true when obj is not a pointer.
	*/
	template <typename T>
	constexpr inline bool is_notnull(T &&obj)
	{
		return detail::dereferencer<T>::is_notnull(std::forward<T>(obj));
	}

	/*!
		\brief Dereference using deref if is_notnull returns true, but use fallback if is_notnull returns false.

		\return deref(ref) if ref is not null; fallback if it is.
	*/
	template <typename T, typename U>
	constexpr inline U &&try_deref(T &&ref, U &&fallback)
	{
		return is_notnull(ref) ? U(deref(ref)) : fallback;
	}

	/*!
		\brief The value type of the result of deref on an object of type T.

		\tparam T The type of object to deref.
	*/
	template <typename T>
	using derefed_t = std::remove_reference_t<decltype(deref(std::declval<T>()))>;
}

#endif
