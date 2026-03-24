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

#ifndef Kros_Utils_move_only_function_hpp
#define Kros_Utils_move_only_function_hpp

#include <functional>
#include <memory>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename R, typename... Args>
		class move_only_function_impl
		{
			public:
				virtual ~move_only_function_impl() = default;

				virtual R operator ()(Args &&... args) = 0;
		};

		template <typename T, typename R, typename... Args>
		class move_only_function_impl_te :
			public move_only_function_impl<R, Args...>
		{
			private:
				T mInner;
			public:
				virtual ~move_only_function_impl_te() = default;

				move_only_function_impl_te(T &&func) :
					mInner(std::move(func))
				{
				}

				virtual R operator ()(Args &&... args) override
				{
					return std::invoke(mInner, std::forward<Args>(args)...);
				}
		};
	}

	/*!
		\ingroup Kros_Cpp_Utils
		\brief Similar to std::function<F>, but does not require that the function object be copyable.

		\tparam F The function signiture.
	*/
	template <typename F>
	class move_only_function;

	/*!
		\brief Similar to std::function<F>, but does not require that the function object be copyable

		\tparam R The function return type.
		\tparam Args The function argument types.
	*/
	template <typename R, typename... Args>
	class move_only_function<R (Args...)>
	{
		public:
			//! \brief Construct an empty move_only_function with no valid stored function object.
			move_only_function();

			//! \brief Construct an empty move_only_function with no valid stored function object.
			move_only_function(std::nullptr_t);

			move_only_function(const move_only_function &obj) = delete;
			move_only_function(move_only_function &obj) = delete;

			/*!
				\brief Move Construct

				This will make obj have no valid stored function object.
			*/
			move_only_function(move_only_function &&obj);

			template <typename F>
			move_only_function(F &&func);

			/*!
				\brief Returns whether a valid function object is stored.

				\returns Whether a valid function object is stored.
			*/
			explicit operator bool() const noexcept;

			move_only_function &operator =(std::nullptr_t);

			/*!
				\brief Move Assign

				This will make rhs have no valid stored function object.
			*/
			move_only_function &operator =(move_only_function &&rhs);

			R operator ()(Args... args);
		private:
			std::unique_ptr<detail::move_only_function_impl<R, Args...>> mFunction;
	};

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)>::move_only_function()
	{
	}

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)>::move_only_function(std::nullptr_t)
	{
	}

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)>::move_only_function(move_only_function &&obj) :
		mFunction(std::move(obj.mFunction))
	{
	}

	template <typename R, typename... Args>
	template <typename F>
	inline move_only_function<R (Args...)>::move_only_function(F &&func) :
		mFunction(std::make_unique<detail::move_only_function_impl_te<F, R, Args...>>(std::forward<F>(func)))
	{
	}

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)>::operator bool() const noexcept
	{
		return mFunction != nullptr;
	}

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)> &move_only_function<R (Args...)>::operator =(std::nullptr_t rhs)
	{
		mFunction = rhs;
		return *this;
	}

	template <typename R, typename... Args>
	inline move_only_function<R (Args...)> &move_only_function<R (Args...)>::operator =(move_only_function &&rhs)
	{
		std::swap(mFunction, rhs.mFunction);
		return *this;
	}

	template <typename R, typename... Args>
	inline R move_only_function<R (Args...)>::operator ()(Args... args)
	{
		if (mFunction)
			return std::invoke(*mFunction, std::forward<Args>(args)...);
		else
			throw std::bad_function_call();
	}
}

#endif
