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
			static Symbol symbol();
			static DataClass symbolic_type();

			ManagedModuleReference Executable;
			std::unordered_set<ManagedModuleReference> Libraries;
			std::filesystem::path WorkingDirectory;
			std::vector<Utils::Text::utf8> Arguments;
			std::vector<Utils::Text::utf8> EnvironmentArguments;
			// TODO: TextEncoding

			GnuLinuxRuntimeSetup(ManagedModuleReference executable);

			GnuLinuxRuntimeSetup
			(
				ManagedModuleReference executable, std::unordered_set<ManagedModuleReference> libraries,
				std::filesystem::path workingDirectory, std::vector<Utils::Text::utf8> arguments, std::vector<Utils::Text::utf8> environmentArguments
			);

			virtual GnuLinuxRuntimeSetup* clone() const& override;
			virtual GnuLinuxRuntimeSetup* clone() && override;
	};

	inline GnuLinuxRuntimeSetup::GnuLinuxRuntimeSetup(ManagedModuleReference executable) :
		Executable(std::move(executable))
	{
	}

	inline GnuLinuxRuntimeSetup::GnuLinuxRuntimeSetup
	(
		ManagedModuleReference executable, std::unordered_set<ManagedModuleReference> libraries,
		std::filesystem::path workingDirectory, std::vector<Utils::Text::utf8> arguments, std::vector<Utils::Text::utf8> environmentArguments
	) :
		Executable(std::move(executable)),
		Libraries(std::move(libraries)),
		WorkingDirectory(std::move(workingDirectory)),
		Arguments(std::move(arguments)),
		EnvironmentArguments(std::move(environmentArguments))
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

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Native::GnuLinuxRuntimeSetup> :
		GeneratedDataClassSymbolicTraits
		<
			Native::GnuLinuxRuntimeSetup,
			SymbolicTypeExportTraits<Native::GnuLinuxRuntimeSetup::symbol>,
			SymbolicTypeDirectBasesTraits<RuntimeSetup>,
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
