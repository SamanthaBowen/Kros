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

#ifndef Kros_Utils_finally_hpp
#define Kros_Utils_finally_hpp

namespace Kros::Utils
{
	// Thanks Chris!

	/*!
		\brief A class for objects that invokes a function when the object is destructed.

		This class is useful for running cleanup code when execution leaves a certain scope,
		regardless of whether it was mostly skipped by a return or a thrown exception.

		This is similar to C#'s finally feature.

		\tparam F The function type.
	*/
	template <typename F>
	class finally
	{

		public:
			/*!
				\brief Construct

				\param destruct The function to call when this is destructed.
			*/
			finally(F destruct);

			finally(const finally &) = delete;

			/*!
				\brief Move Construct

				This will cancel other so that it will not run its destruction function when destructed.
			*/
			finally(finally &&other);

			~finally() noexcept(noexcept(std::declval<F>()()));

			finally &operator =(const finally &) = delete;

			/*!
				\brief Move Assign

				This will cancel other so that it will not run its destruction function when destructed.
			*/
			finally &operator =(finally &&other);

			/*!
				\brief Deactivate this so that it will not run its destruction function when destructed.
			*/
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

#endif
