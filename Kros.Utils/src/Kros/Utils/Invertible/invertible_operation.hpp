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

#ifndef Kros_Utils_Invertible_invertible_operation_hpp
#define Kros_Utils_Invertible_invertible_operation_hpp

#include <functional>

#include "inverse.hpp"

namespace Kros::Utils
{
	/*
		HACK: Name lookup in invertible_operation's constructor insists on looking at member functions because of inverse(), so we'll have
		an intermediate function in a `detail` namespace so we can use qualfied name lookup to get around this.
	*/
	namespace detail
	{
		template <typename F>
		auto inverse_impl(F &&op)
		{
			return inverse(std::forward<F>(op));
		}
	}

	/*!
		\brief Similar to std::function<F>, but it can be inverted.

		\tparam F The function signiture.
	*/
	template <typename F>
	class invertible_operation;

	/*!
		\brief Similar to std::function<F>, but it can be inverted.

		\tparam Out The function return type.
		\tparam In The type of the function's only argument.
	*/
	template <typename Out, typename In>
	class invertible_operation<Out(In)>
	{
		template <typename F>
		friend class Utils::invertible_operation;

		public:
			/*!
				\brief Construct with the function object op.

				inverse(op) must be a valid expression resulting in a function object with an effective signiture of In(Out).
			*/
			template <typename Op>
			invertible_operation(Op &&op);

			template <typename Arg>
			Out operator()(Arg &&arg) const;

			/*!
				\brief Gets the inverse of this function object.

				Ideally, applying the inverse of this could undo this function. For example, `arg == func.inverse()(func(arg))` should always be true.
				We write "ideally", because floating-point math does not have perfect precision.

				\returns An invertible_operation holding a function object that is the inverse of the function object held by this.
			*/
			invertible_operation<In(Out)> inverse() const;
		private:
			std::function<Out(In)> mOp;
			std::function<In(Out)> mInverseOp;

			invertible_operation(std::function<Out(In)> op, std::function<In(Out)> inverseOp);
	};

	template <typename F>
	auto inverse(const invertible_operation<F> &op)
	{
		return op.inverse();
	}

	template <typename Out, typename In>
	template <typename Op>
	invertible_operation<Out(In)>::invertible_operation(Op &&op) :
		mOp(op),
		mInverseOp(detail::inverse_impl(op))
	{
	}

	template <typename Out, typename In>
	invertible_operation<Out(In)>::invertible_operation(std::function<Out(In)> op, std::function<In(Out)> inverseOp) :
		mOp(std::move(op)),
		mInverseOp(std::move(inverseOp))
	{
	}

	template <typename Out, typename In>
	template <typename Arg>
	Out invertible_operation<Out(In)>::operator()(Arg &&arg) const
	{
		return mOp(std::forward<Arg>(arg));
	}

	template <typename Out, typename In>
	invertible_operation<In(Out)> invertible_operation<Out(In)>::inverse() const
	{
		return invertible_operation<In(Out)>(mInverseOp, mOp);
	}
}

#endif
