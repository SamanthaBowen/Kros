#ifndef Kros_Aux_Input_Access_hpp
#define Kros_Aux_Input_Access_hpp

#include "Path.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief Access value.

		Invokes lhs.Access(rhs).
	*/
	template <typename L, typename R>
	inline auto Access(L &lhs, const Path<R> &rhs)
	{
		return lhs.Access(rhs);
	}
}

#endif
