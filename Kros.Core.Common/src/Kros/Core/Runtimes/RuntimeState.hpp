#ifndef Kros_Core_Runtimes_RuntimeState_hpp
#define Kros_Core_Runtimes_RuntimeState_hpp

namespace Kros::Core
{
	enum class RuntimeState
	{
		NotStarted	= 0,
		Running		= 1,
		Paused		= 2,
		Stopped		= 3,
	};
}

#endif
