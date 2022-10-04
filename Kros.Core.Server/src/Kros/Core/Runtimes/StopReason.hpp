#ifndef Kros_Core_Runtimes_StopReason_hpp
#define Kros_Core_Runtimes_StopReason_hpp

#include <variant>

namespace Kros::Core
{
	struct SuccessfulExitReason
	{
	};
	
	struct ForceStopReason
	{
		// TODO: Invocation
	};
	
	class StopReason :
		public std::variant<SuccessfulExitReason, std::exception_ptr, ForceStopReason>
	{
		// TODO: May need to use custom exception type instead of C++'s.
		
		public:
			StopReason(SuccessfulExitReason other);
			StopReason(std::exception_ptr other);
			StopReason(ForceStopReason other);
	};
	
	inline StopReason::StopReason(SuccessfulExitReason other) :
		std::variant<SuccessfulExitReason, std::exception_ptr, ForceStopReason>(std::move(other))
	{
	}
	
	inline StopReason::StopReason(std::exception_ptr other) :
		std::variant<SuccessfulExitReason, std::exception_ptr, ForceStopReason>(std::move(other))
	{
	}
	
	inline StopReason::StopReason(ForceStopReason other) :
		std::variant<SuccessfulExitReason, std::exception_ptr, ForceStopReason>(std::move(other))
	{
	}
}

#endif
