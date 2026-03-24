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

#ifndef Viejo_Parameter_hpp
#define Viejo_Parameter_hpp

#include <string_view>
#include <mono/metadata/attrdefs.h>

namespace Mono
{
	class Method;
	class Type;
	
	class Parameter
	{
		friend Method;
		
		public:
			enum class Attribute
			{
				In			= MONO_PARAM_ATTR_IN,
				Out			= MONO_PARAM_ATTR_OUT,
				Optional	= MONO_PARAM_ATTR_OPTIONAL,
				// TODO: Other Attributes
			};
			
			Parameter(const Parameter& other) = delete;
			Parameter(Parameter&& other);
			
			~Parameter();
			
			uint32_t GetPosition() const;
			Type GetType() const;
			std::string_view GetName() const;
			bool GetIsOut() const;
			// TODO: GetCustomAttributes
			// TODO: GetObject(Domain domain)?
		private:
			uint32_t mPosition;
			Type mType;
			const char* mName;
			bool mIsOut;
			
			Parameter(uint32_t position, Type type, const char* name, bool isOut);
	};
}

#include "Type.hpp"

namespace Mono
{
	inline Parameter::Parameter(uint32_t position, Type type, const char* name, bool isOut) :
		mPosition(position),
		mType(type),
		mName(name),
		mIsOut(isOut)
	{
	}
	
	inline uint32_t Parameter::GetPosition() const
	{
		return mPosition;
	}
	
	inline Type Parameter::GetType() const
	{
		return mType;
	}
	
	inline std::string_view Parameter::GetName() const
	{
		return std::string_view(mName);
	}
	
	inline bool Parameter::GetIsOut() const
	{
		return mIsOut;
	}
}

#endif
