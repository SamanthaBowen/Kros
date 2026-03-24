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

#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxFailureExit_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxFailureExit_hpp

#include "Kros/Core/Runtimes/Runtime.hpp"

namespace Kros::Core::Native::detail
{
	class GnuLinuxFailureExit :
		public std::exception
	{
		public:
			GnuLinuxFailureExit(int exitCode);
			GnuLinuxFailureExit(int exitCode, std::string what);
			virtual ~GnuLinuxFailureExit() = default;
			
			virtual const char* what() const noexcept override;
		private:
			int mExitCode;
			std::string mWhat;
	};
	
	inline GnuLinuxFailureExit::GnuLinuxFailureExit(int exitCode) :
		GnuLinuxFailureExit
		(
			exitCode,
			"GNU/Linux Runtime Failure Exit " + std::to_string(exitCode)
		)
	{
	}
	
	inline GnuLinuxFailureExit::GnuLinuxFailureExit(int exitCode, std::string what) :
		mExitCode(exitCode),
		mWhat(std::move(what))
	{
	}
	
	inline const char* GnuLinuxFailureExit::what() const noexcept
	{
		return mWhat.c_str();
	}
}

#endif
