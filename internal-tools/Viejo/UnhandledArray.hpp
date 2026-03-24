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

#ifndef Viejo_UnhandledArray_hpp
#define Viejo_UnhandledArray_hpp

namespace Mono
{
	class Domain;
	class Method;
	class Class;
	class UnhandledObject;
	class Array;
	
	struct ArrayBound
	{
		constexpr static ArrayBound Bounds(ssize_t lowerBound, ssize_t upperBound);
		
		constexpr ArrayBound(size_t length);
		constexpr ArrayBound(size_t length, ssize_t lowerBound);
		
		size_t Length;
		ssize_t LowerBound;
		
		constexpr size_t GetLength() const;
		constexpr ssize_t GetLowerBound() const;
		constexpr ssize_t GetUpperBound() const;
	};
	
	class UnhandledArray
	{
		friend Domain;
		friend Method;
		friend Array;
		friend UnhandledObject;
		
		public:
			~UnhandledArray();
			
			operator UnhandledObject() const;
			
			MonoArray* GetInternal() const;
			Domain GetDomain() const;
			Class GetClass() const;
			UnhandledString ToString() const;
			
			// TODO: template <typename T> T at(size_t pos) const;?
			
			// TODO: size_t size() const;
			// TODO: bool empty() const;
			
			template <typename T>
			T Get(size_t index);
			
			template <typename T>
			void Set(size_t index, T value);
		private:
			MonoArray* mInternal;
			
			UnhandledArray(const UnhandledArray& other) = delete;
			UnhandledArray(UnhandledArray&& other);
			
			UnhandledArray(MonoArray* internal);
	};
}

#include "Class.hpp"
#include "UnhandledObject.hpp"
#include "UnhandledString.hpp"

namespace Mono
{
	constexpr ArrayBound ArrayBound::Bounds(ssize_t lowerBound, ssize_t upperBound)
	{
		return ArrayBound(upperBound - lowerBound, lowerBound);
	}
	
	constexpr ArrayBound::ArrayBound(size_t length, ssize_t lowerBound) :
		Length(length),
		LowerBound(lowerBound)
	{
	}
	
	constexpr ArrayBound::ArrayBound(size_t length) :
		ArrayBound(length, 0)
	{
	}
	
	constexpr size_t ArrayBound::GetLength() const
	{
		return Length;
	}
	
	constexpr ssize_t ArrayBound::GetLowerBound() const
	{
		return LowerBound;
	}
	
	constexpr ssize_t ArrayBound::GetUpperBound() const
	{
		return LowerBound + Length;
	}
	
	inline UnhandledArray::UnhandledArray(UnhandledArray&& other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline UnhandledArray::UnhandledArray(MonoArray* internal) :
		mInternal(std::exchange(internal, nullptr)) // Erase the argument so the conservative scanner can collect.
	{
	}
	
	inline UnhandledArray::~UnhandledArray()
	{
		// Erase the internal pointer so the conservative scanner can collect.
		mInternal = nullptr;
	}
	
	inline MonoArray* UnhandledArray::GetInternal() const
	{
		return mInternal;
	}
	
	inline UnhandledArray::operator UnhandledObject() const
	{
		return (MonoObject*)(mInternal);
	}
	
	inline Domain UnhandledArray::GetDomain() const
	{
		return UnhandledObject(*this).GetDomain();
	}
	
	inline Class UnhandledArray::GetClass() const
	{
		return UnhandledObject(*this).GetClass();
	}
	
	inline UnhandledString UnhandledArray::ToString() const
	{
		return UnhandledObject(*this).ToString();
	}
	
	template <typename T>
	T UnhandledArray::Get(size_t index)
	{
		Class class_ = GetClass();
		size_t elementSize = mono_array_element_size(class_.GetInternal());
		
		detail::TypeTraits<T>::Get
		(
			mono_array_addr_with_size(mInternal, elementSize, index),
			class_.GetElementClass(),
			std::bind
			(
				mono_object_get_domain,
				mInternal
			)
		);
	}
	
	template <typename T>
	void UnhandledArray::Set(size_t index, T value)
	{
		Class class_ = GetClass();
		size_t elementSize = mono_array_element_size(GetClass().GetInternal());
		
		detail::TypeTraits<T>::Set
		(
			mono_array_addr_with_size(mInternal, elementSize, index),
			value,
			class_.GetElementClass(),
			std::bind
			(
				&UnhandledArray::GetDomain,
				this
			)
		);
	}
}

#endif
