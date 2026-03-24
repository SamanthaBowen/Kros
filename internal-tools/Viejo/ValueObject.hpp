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

#ifndef Viejo_ValueObject_hpp
#define Viejo_ValueObject_hpp

#include <boost/dynamic_bitset/dynamic_bitset.hpp>
#include <vector>

namespace Mono
{
	class Class;
	class GcHandle;
	class UnhandledObject;
	class UnhandledValueObject;
	
	void swap(ValueObject& lhs, ValueObject& rhs);
	
	class ValueObject
	{
		friend void Mono::swap(ValueObject& lhs, ValueObject& rhs);
		
		public:
			ValueObject(const ValueObject& other);
			ValueObject(ValueObject&& other);
			
			ValueObject(const UnhandledValueObject& other);
			
			// Empty Constructor
			ValueObject(Class class_);
			
			explicit ValueObject(const UnhandledObject& other);
			
			~ValueObject();
			
			operator const UnhandledValueObject() const;
			operator UnhandledValueObject();
			
			template <typename T>
			explicit operator T() const;
			
			ValueObject& operator=(UnhandledObject rhs);
			ValueObject& operator=(const UnhandledValueObject &rhs);
			void Clear();
			
			Class GetClass() const;
			void* GetData();
			const void* GetData() const;
			
			template <typename T = UnhandledObject>
			T GetFieldValue(Field field) const;
			
			template <typename T>
			void SetFieldValue(Field field, T value);
		private:
			using Data = std::byte[];
			
			Class mClass;
			Data* mData;
			boost::dynamic_bitset<uint8_t> mIsReferenceByFieldIndex;
			MonoClassField* mFieldsBase;
			size_t mFieldSize;
			std::vector<std::pair<Field, GcHandle>> mGcHandles;
			
			void Initialize(Class class_);
			void CopyData(const UnhandledValueObject& obj);
	};
}

namespace Mono
{
	inline void swap(ValueObject& lhs, ValueObject& rhs)
	{
		swap(lhs.mClass, rhs.mClass);
		swap(lhs.mData, rhs.mData);
		std::swap(lhs.mFieldsBase, rhs.mFieldsBase);
		swap(lhs.mIsReferenceByFieldIndex, rhs.mIsReferenceByFieldIndex);
		swap(lhs.mGcHandles, rhs.mGcHandles);
	}
	
	inline ValueObject::ValueObject(const ValueObject& other) :
		ValueObject((const UnhandledValueObject)(other))
	{
	}
	
	inline ValueObject::ValueObject(ValueObject&& other) :
		ValueObject(GetVoidClass())
	{
		swap(*this, other);
	}
	
	inline ValueObject::ValueObject(const UnhandledValueObject& other) :
		ValueObject(other.GetClass())
	{
		CopyData(other);
	}
	
	inline ValueObject::ValueObject(const UnhandledObject& other) :
		ValueObject(UnhandledValueObject(other))
	{
	}
	
	inline ValueObject::ValueObject(Class class_) :
		mClass(class_)
	{
		Initialize(class_);
	}
	
	void ValueObject::Initialize(Class class_)
	{
		mClass = class_;
		
		const auto allocInfo = mClass.GetValueAllocationInfo();
		mData = (Data*)(std::aligned_alloc(allocInfo.Alignment, allocInfo.Size));
		
		const auto& fields = class_.GetFields();
		
		mIsReferenceByFieldIndex = boost::dynamic_bitset<uint8_t>(class_.GetFields().size());
		mGcHandles.clear();
		
		if (fields.size() == 0)
			mFieldsBase = nullptr;
		else
		{
			mFieldsBase = *(fields.begin());
			mFieldSize = 1;
			
			auto fieldIter = fields.begin();
			
			for (size_t i = 0; i < fields.size(); ++i)
			{
				const auto field = *fieldIter;
				const auto fieldType = field.GetType();
				
				if (i == 1)
					mFieldSize = (std::byte*)(field.GetInternal()) - (std::byte*)(mFieldsBase);
				
				if (fieldType.GetIsObjectReferenceType())
				{
					mIsReferenceByFieldIndex[i] = true;
					mGcHandles.emplace_back(field, nullptr);
				}
				else if (fieldType.GetIsValueType())
					mIsReferenceByFieldIndex[i] = false;
				else
					throw std::logic_error("Field has a type that is not recognized as either a value type or a reference type.");
				
				++fieldIter;
			}
			
			mGcHandles.shrink_to_fit();
		}
		
		Clear();
	}
	
	void ValueObject::CopyData(const UnhandledValueObject& obj)
	{
		mono_value_copy(GetData(), const_cast<void*>(obj.GetData()), mClass);
		
		for (auto& handlePair : mGcHandles)
			handlePair.second = GcHandle(GetFieldValue<UnhandledObject>(handlePair.first), true);
	}
	
	inline ValueObject::~ValueObject()
	{
		std::free(mData);
	}
	
	inline ValueObject::operator UnhandledValueObject()
	{
		return UnhandledValueObject(mClass, mData);
	}
	
	inline ValueObject::operator const UnhandledValueObject() const
	{
		return UnhandledValueObject(mClass, mData);
	}
	
	template <typename T>
	inline ValueObject::operator T() const
	{
		return T((const UnhandledValueObject)(*this));
	}
	
	inline ValueObject& ValueObject::operator=(UnhandledObject rhs)
	{
		return *this = (const UnhandledValueObject)(rhs);
	}
	
	inline ValueObject& ValueObject::operator=(const UnhandledValueObject &rhs)
	{
		if (mClass != rhs.GetClass())
			Initialize(mClass);
		
		CopyData(rhs);
		return *this;
	}
	
	inline void ValueObject::Clear()
	{
		std::fill(&(*mData)[0], &(*mData)[mClass.GetValueAllocationInfo().Size], std::byte(0));
			
		for (auto& handlePair : mGcHandles)
			handlePair.second = nullptr;
	}
	
	inline Class ValueObject::GetClass() const
	{
		return mClass;
	}
	
	inline void* ValueObject::GetData()
	{
		return mData;
	}
	
	inline const void* ValueObject::GetData() const
	{
		return mData;
	}
	
	template <typename T>
	inline T ValueObject::GetFieldValue(Field field) const
	{
		return ( (const UnhandledValueObject)(*this) ).GetFieldValue<T>(field);
	}
	
	template <typename T>
	inline void ValueObject::SetFieldValue(Field field, T value)
	{
		const size_t fieldIndex = ((std::byte*)(field.GetInternal()) - (std::byte*)(mFieldsBase))/mFieldSize;
		
		if (mIsReferenceByFieldIndex[fieldIndex])
		{
			for (auto& handlePair : mGcHandles)
				handlePair.second = GcHandle(UnhandledObject(value), true);
		}
	}
}

#endif
