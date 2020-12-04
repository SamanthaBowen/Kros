#ifndef Unicorn_Aux_Input_Access_hpp
#define Unicorn_Aux_Input_Access_hpp

#include "Path.hpp"

namespace Unicorn::Aux::Input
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
