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
