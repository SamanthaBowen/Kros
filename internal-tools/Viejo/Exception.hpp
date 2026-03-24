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

#ifndef Viejo_Exception_hpp
#define Viejo_Exception_hpp

#include <stdexcept>
#include <string>

namespace Mono
{
	class Object;
	
	class Exception :
		public std::exception
	{
		public:
			explicit Exception(Object other);
			
			operator const Object &() const;
			
			virtual const char* what() const noexcept override final;
			
			Class GetClass() const;
			UnhandledString ToString() const;
		private:
			Object mObject;
			std::string mWhat;
	};
}

#include "UnhandledArray.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	inline Exception::Exception(Object other) :
		mObject(std::move(other)),
		mWhat(mObject.ToString())
	{
	}
	
	inline Exception::operator const Object &() const
	{
		return mObject;
	}
	
	inline const char* Exception::what() const noexcept
	{
		return mWhat.c_str();
	}
	
	inline Class Exception::GetClass() const
	{
		return mObject.GetClass();
	}
	
	inline UnhandledString Exception::ToString() const
	{
		return mObject.ToString();
	}
}

#endif
