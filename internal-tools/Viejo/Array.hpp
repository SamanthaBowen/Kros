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

#ifndef Viejo_Array_hpp
#define Viejo_Array_hpp

namespace Mono
{
	class UnhandledObject;
	class Object;
	class UnhandledArray;
	class UnhandledString;
	
	class Array
	{
		public:
			Array(UnhandledArray other);
			explicit Array(UnhandledObject other);
			
			operator UnhandledArray() const;
			operator UnhandledObject() const;
			operator Object() const;
			
			MonoArray* GetInternal() const;
			Class GetClass() const;
			UnhandledString ToString() const;
			
			// TODO: template <typename T> T at(size_t pos) const;?
			
			// TODO: size_t size() const;
			// TODO: bool empty() const;
			
			template <typename T>
			T Get(size_t index) const;
			
			template <typename T>
			void Set(size_t index, T value) const;
		private:
			Object mObject;
	};
}

#include "UnhandledArray.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	inline Array::Array(UnhandledObject other) :
		Array(UnhandledArray(std::move(other)))
	{
	}
	
	inline Array::Array(UnhandledArray other) :
		mObject((MonoObject*)(other.GetInternal()))
	{
	}
	
	inline MonoArray* Array::GetInternal() const
	{
		return (MonoArray*)(mObject.GetInternal());
	}
	
	inline Array::operator UnhandledArray() const
	{
		return UnhandledArray(GetInternal());
	}
	
	inline Array::operator UnhandledObject() const
	{
		return mObject;
	}
	
	inline Array::operator Object() const
	{
		return mObject;
	}
	
	inline Class Array::GetClass() const
	{
		return UnhandledArray(*this).GetClass();
	}
	
	inline UnhandledString Array::ToString() const
	{
		return UnhandledObject(*this).ToString();
	}
	
	template <typename T>
	T Array::Get(size_t index) const
	{
		return UnhandledArray(*this).Get<T>(index);
	}
	
	template <typename T>
	void Array::Set(size_t index, T value) const
	{
		UnhandledArray(*this).Set<T>(index, value);
	}
}

#endif
