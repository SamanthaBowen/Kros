#ifndef Unicorn_Utils_move_only_function_hpp
#define Unicorn_Utils_move_only_function_hpp

#include <memory>

namespace Unicorn::Utils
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

	template <typename F>
	class move_only_function;
	
	template <typename R, typename... Args>
	class move_only_function<R (Args...)>
	{
		public:
			move_only_function();
			move_only_function(std::nullptr_t np);

			move_only_function(const move_only_function &obj) = delete;
			move_only_function(move_only_function &&obj);

			template <typename F>
			move_only_function(F &&func);

			explicit operator bool() const noexcept;

			move_only_function &operator =(std::nullptr_t rhs);
			move_only_function &operator =(move_only_function &&rhs);

			R operator ()(Args... args);
		private:
			std::unique_ptr<detail::move_only_function_impl<R, Args...>> mFunction;
	};

	template <typename R, typename... Args>
	move_only_function<R (Args...)>::move_only_function()
	{
	}

	template <typename R, typename... Args>
	move_only_function<R (Args...)>::move_only_function(std::nullptr_t np)
	{
	}

	template <typename R, typename... Args>
	move_only_function<R (Args...)>::move_only_function(move_only_function &&obj) :
		mFunction(std::move(obj.mFunction))
	{
	}

	template <typename R, typename... Args>
	template <typename F>
	move_only_function<R (Args...)>::move_only_function(F &&func) :
		mFunction(std::make_unique<detail::move_only_function_impl_te<F, R, Args...>>(std::move(func)))
	{
	}

	template <typename R, typename... Args>
	move_only_function<R (Args...)>::operator bool() const noexcept
	{
		return mFunction != nullptr;
	}

	template <typename R, typename... Args>
	move_only_function<R (Args...)> &move_only_function<R (Args...)>::operator =(std::nullptr_t rhs)
	{
		mFunction = rhs;
		return *this;
	}

	template <typename R, typename... Args>
	move_only_function<R (Args...)> &move_only_function<R (Args...)>::operator =(move_only_function &&rhs)
	{
		std::swap(mFunction, rhs.mFunction);
		return *this;
	}

	template <typename R, typename... Args>
	R move_only_function<R (Args...)>::operator ()(Args... args)
	{
		if (mFunction)
			return std::invoke(*mFunction, std::forward<Args>(args)...);
		else
			throw std::bad_function_call();
	}
}

#endif
