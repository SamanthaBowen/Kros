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
