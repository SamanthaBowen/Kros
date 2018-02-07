#ifndef Unicorn_Utils_finally_hpp
#define Unicorn_Utils_finally_hpp

namespace Unicorn
{
namespace Utils
{
	// Thanks Chris!

	template <typename F>
	class finally
	{

		public:
			finally(F destruct);

			finally(const finally &) = delete;
			finally(finally &&other);

			~finally() noexcept(noexcept(std::declval<F>()()));

			finally &operator =(const finally &) = delete;
			finally &operator =(finally &&other);

			void cancel();
		private:
			F mDestruct;
			bool mActive = false;
	};

	template <typename F>
	finally(F) -> finally<F>;

	template <typename F>
	inline finally<F>::finally(F destruct) :
		mDestruct(std::move(destruct)),
		mActive(true)
	{
	}

	template <typename F>
	inline finally<F>::finally(finally &&other) :
		mDestruct(std::move(other.mDestruct)),
		mActive(std::exchange(other.mActive, false))
	{
	}

	template <typename F>
	inline finally<F>::~finally() noexcept(noexcept(std::declval<F>()()))
	{
		mDestruct();
	}

	template <typename F>
	inline finally<F> &finally<F>::operator =(finally &&other)
	{
		std::swap(mDestruct, other.mDestruct);
		std::swap(mActive, other.mActive);
	}

	template <typename F>
	inline void finally<F>::cancel()
	{
		mActive = false;
	}
}
}

#endif
