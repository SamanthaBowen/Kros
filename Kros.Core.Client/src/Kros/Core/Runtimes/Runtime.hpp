#ifndef Kros_Core_Runtimes_Runtime_hpp
#define Kros_Core_Runtimes_Runtime_hpp

namespace Kros::Core
{
	// TODO: class Runtime

	namespace ThisRuntime
	{
		void HardPause();
		void HardExit();
		// TODO: void HardStop(StopReason);

		void WaitWhileProviding();
	}
}

#endif
