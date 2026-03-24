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

#ifndef Viejo_MethodDescription_hpp
#define Viejo_MethodDescription_hpp

#include <string_view>
#include <mono/metadata/debug-helpers.h>

namespace Mono
{
	class MethodDescription
	{
		public:
			MethodDescription(const MethodDescription &other) = delete;
			
			// TODO: MethodDescription(std::string_view name, );
			~MethodDescription();
			
			constexpr MonoMethodDesc* GetInternal();
		private:
			MonoMethodDesc* mInternal;
	};
	
	inline MethodDescription::~MethodDescription()
	{
		if (mInternal)
			mono_method_desc_free(mInternal);
	}
	
	inline constexpr MonoMethodDesc* MethodDescription::GetInternal()
	{
		return mInternal;
	}
}

#endif
