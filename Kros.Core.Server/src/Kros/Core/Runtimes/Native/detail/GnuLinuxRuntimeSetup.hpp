#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeSetup_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeSetup_hpp

#include <filesystem>
#include <unordered_set>
#include <Kros/Core/Runtimes/RuntimeSetup.hpp>

#include "Kros/Core/Runtimes/ManagedModuleReference.hpp"

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeSetup :
		public RuntimeSetup
	{
		public:
			ManagedModuleReference Executable;
			std::unordered_set<ManagedModuleReference> Libraries;
			std::filesystem::path WorkingDirectory;
			std::vector<std::string> Arguments;
			std::vector<std::string> EnvironmentArguments;

			GnuLinuxRuntimeSetup(ManagedModuleReference executable);

			virtual GnuLinuxRuntimeSetup* clone() const& override;
			virtual GnuLinuxRuntimeSetup* clone() && override;
	};

	inline GnuLinuxRuntimeSetup::GnuLinuxRuntimeSetup(ManagedModuleReference executable) :
		Executable(std::move(executable))
	{
	}

	inline GnuLinuxRuntimeSetup* GnuLinuxRuntimeSetup::clone() const&
	{
		return new GnuLinuxRuntimeSetup(*this);
	}

	inline GnuLinuxRuntimeSetup* GnuLinuxRuntimeSetup::clone() &&
	{
		return new GnuLinuxRuntimeSetup(std::move(*this));
	}
}

#endif
