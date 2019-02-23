#ifndef Unicorn_Aux_Media_PoolExhaustionBehavior_hpp
#define Unicorn_Aux_Media_PoolExhaustionBehavior_hpp

namespace Unicorn::Aux::Media
{
	enum class PoolExhaustionBehavior
	{
		ThrowException,
		DropNew,
		// TODO: DropEarliest,
		// TODO: Pause
	};
}

#endif
