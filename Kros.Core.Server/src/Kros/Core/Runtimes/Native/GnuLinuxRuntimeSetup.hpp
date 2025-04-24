#ifndef Kros_Core_Runtimes_Native_GnuLinuxRuntimeSetup_hpp
#define Kros_Core_Runtimes_Native_GnuLinuxRuntimeSetup_hpp

#include <filesystem>
#include <unordered_set>
#include <Kros/Core/Runtimes/RuntimeSetup.hpp>
#include <Kros/Core/Symbolic/DataClass.hpp>
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>

#include "Kros/Core/Runtimes/ManagedModuleReference.hpp"

namespace Kros::Core::Native
{
	class GnuLinuxRuntimeSetup :
		public RuntimeSetup
	{
		public:
			using direct_bases = std::tuple<RuntimeSetup>;

			static Symbol symbol();
			static DataClass symbolic_type();

			ManagedModuleReference Executable;
			std::unordered_set<ManagedModuleReference> Libraries;
			std::filesystem::path WorkingDirectory;
			std::vector<Utils::Text::utf8> Arguments;
			std::vector<Utils::Text::utf8> EnvironmentArguments;
			// TODO: TextEncoding

			virtual GnuLinuxRuntimeSetup* clone() const& override;
			virtual GnuLinuxRuntimeSetup* clone() && override;
	};

	inline GnuLinuxRuntimeSetup* GnuLinuxRuntimeSetup::clone() const&
	{
		return new GnuLinuxRuntimeSetup(*this);
	}

	inline GnuLinuxRuntimeSetup* GnuLinuxRuntimeSetup::clone() &&
	{
		return new GnuLinuxRuntimeSetup(std::move(*this));
	}
}

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Native::GnuLinuxRuntimeSetup> :
		GeneratedDataClassSymbolicTraits
		<
			Native::GnuLinuxRuntimeSetup,
			SymbolicTypeExportTraits<Native::GnuLinuxRuntimeSetup::symbol>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(Native::GnuLinuxRuntimeSetup::symbol(), "Executable"); }, &Native::GnuLinuxRuntimeSetup::Executable>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(Native::GnuLinuxRuntimeSetup::symbol(), "Libraries"); }, &Native::GnuLinuxRuntimeSetup::Libraries>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(Native::GnuLinuxRuntimeSetup::symbol(), "WorkingDirectory"); }, &Native::GnuLinuxRuntimeSetup::WorkingDirectory>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(Native::GnuLinuxRuntimeSetup::symbol(), "Arguments"); }, &Native::GnuLinuxRuntimeSetup::Arguments>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(Native::GnuLinuxRuntimeSetup::symbol(), "EnvironmentArguments"); }, &Native::GnuLinuxRuntimeSetup::EnvironmentArguments>
		>
	{
	};
}

#endif
