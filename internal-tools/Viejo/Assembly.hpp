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

#ifndef Viejo_Assembly_hpp
#define Viejo_Assembly_hpp

#include <mono/metadata/assembly.h>
#include "AssemblyName.hpp"
#include "Image.hpp"

namespace Mono
{
	class Assembly
	{
		public:
			Assembly(const Assembly &other) = delete;
			Assembly(Assembly &&other);
			
			Assembly(MonoAssembly* internal);
			
			~Assembly();
			
			MonoAssembly* GetInternal();
			AssemblyName GetName();
			Image GetImage();
		private:
			MonoAssembly* mInternal;
	};
	
	inline Assembly::Assembly(Assembly &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline Assembly::Assembly(MonoAssembly* internal) :
		mInternal(internal)
	{
	}
	
	inline Assembly::~Assembly()
	{
		//if (mInternal)
		//	mono_assembly_close(mInternal);
	}
	
	inline MonoAssembly* Assembly::GetInternal()
	{
		return mInternal;
	}
	
	inline AssemblyName Assembly::GetName()
	{
		return mono_assembly_get_name(mInternal);
	}
	
	inline Image Assembly::GetImage()
	{
		return mono_assembly_get_image(mInternal);
	}
}

#endif
