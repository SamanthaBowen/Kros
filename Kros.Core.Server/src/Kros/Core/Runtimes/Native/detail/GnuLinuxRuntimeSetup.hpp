#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeSetup_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeSetup_hpp

#include <filesystem>
#include <unordered_set>

#include "Kros/Core/Runtimes/ManagedModuleReference.hpp"

namespace Kros::Core::Native::detail
{
	struct GnuLinuxRuntimeSetup
	{
		ManagedModuleReference Executable;
		std::unordered_set<ManagedModuleReference> Libraries;
		std::filesystem::path WorkingDirectory;
		std::vector<std::string> Arguments;
		std::vector<std::string> EnvironmentArguments;
	};
}

#endif
