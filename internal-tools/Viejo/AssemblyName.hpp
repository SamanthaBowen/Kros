/*
	Viejo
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

#ifndef Viejo_AssemblyName_hpp
#define Viejo_AssemblyName_hpp

#include <string_view>
#include <mono/metadata/assembly.h>

namespace Mono
{
	struct AssemblyVersion
	{
		uint16_t Major;
		uint16_t Minor;
		uint16_t Build;
		uint16_t Revision;
	};
	
	class AssemblyName
	{
		public:
			AssemblyName(const AssemblyName &other) = delete;
			AssemblyName(AssemblyName &&other);
			
			AssemblyName(MonoAssemblyName* internal);
			
			~AssemblyName();
			
			MonoAssemblyName* GetInternal();
			std::string_view GetName();
			std::string_view GetCulture();
			AssemblyVersion GetVersion();
			// TODO: Public Key Token
		private:
			MonoAssemblyName* mInternal;
			bool mOwns;
	};
	
	inline AssemblyName::AssemblyName(AssemblyName &&other) :
		mInternal(std::exchange(other.mInternal, nullptr)),
		mOwns(std::exchange(other.mOwns, false))
	{
	}
	
	inline AssemblyName::AssemblyName(MonoAssemblyName* internal) :
		mInternal(internal),
		mOwns(false)
	{
	}
	
	inline AssemblyName::~AssemblyName()
	{
		if (mOwns)
			mono_assembly_name_free(mInternal);
	}
	
	inline MonoAssemblyName* AssemblyName::GetInternal()
	{
		return mInternal;
	}
	
	std::string_view AssemblyName::GetName()
	{
		return std::string_view(mono_assembly_name_get_name(mInternal));
	}
	
	std::string_view AssemblyName::GetCulture()
	{
		return std::string_view(mono_assembly_name_get_culture(mInternal));
	}
	
	AssemblyVersion AssemblyName::GetVersion()
	{
		AssemblyVersion version;
		
		version.Major =
			mono_assembly_name_get_version
			(
				mInternal,
				&version.Minor, &version.Build, &version.Revision
			);
		
		return version;
	}
}

#endif
