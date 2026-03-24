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

// HACK:
#include "ElementFormat.hpp"

#ifndef Kros_XrUi_Scenes_ElementReference_hpp
#define Kros_XrUi_Scenes_ElementReference_hpp

namespace Kros::XrUi::Scenes
{
	class ElementReference;

	class ConstElementReference
	{
		friend ElementReference;

		public:
			ConstElementReference(ElementReference obj);
			ConstElementReference(const void* address, ElementFormat format);

			const void* data() const;

			template <typename T>
			explicit operator T() const;

			ConstElementReference Get(Attribute attribute) const;

			template <typename T>
			T Get() const;

			template <typename T>
			T Get(ElementFormat format) const;
		private:
			const void* mPtr;
			ElementFormat mFormat;

			void GetIndirect(void* valuePtr, ElementFormat format) const;
	};

	class ElementReference
	{
		friend ConstElementReference;

		public:
			ElementReference(void* address, ElementFormat format);

			void* data() const;

			template <typename T>
			explicit operator T() const;

			template <typename T>
			const ElementReference& operator =(T value) const;

			ElementReference Get(Attribute attribute) const;

			template <typename T>
			T Get() const;

			template <typename T>
			T Get(Attribute attribute) const;

			template <typename T>
			T Get(ElementFormat format) const;

			template <typename T>
			void Set(T value) const;

			template <typename T>
			void Set(T value, ElementFormat format) const;

			void Set(ConstElementReference ref) const;
		private:
			void* mPtr;
			ElementFormat mFormat;

			void GetIndirect(void* valuePtr, ElementFormat format) const;
			void SetIndirect(const void* valuePtr, ElementFormat format) const;
	};
}

#include "ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	inline ConstElementReference::ConstElementReference(ElementReference obj) :
		mPtr(obj.mPtr),
		mFormat(obj.mFormat)
	{
	}

	inline ConstElementReference::ConstElementReference(const void* address, ElementFormat format) :
		mPtr(address),
		mFormat(format)
	{
	}

	inline ElementReference::ElementReference(void* address, ElementFormat format) :
		mPtr(address),
		mFormat(format)
	{
	}

	inline const void* ConstElementReference::data() const
	{
		return mPtr;
	}

	inline void* ElementReference::data() const
	{
		return mPtr;
	}

	template <typename T>
	inline ConstElementReference::operator T() const
	{
		return Get<T>();
	}

	template <typename T>
	inline ElementReference::operator T() const
	{
		return Get<T>();
	}

	template <typename T>
	inline const ElementReference& ElementReference::operator =(T value) const
	{
		Set(value);
		return *this;
	}

	template <typename T>
	inline T ConstElementReference::Get() const
	{
		return Get<T>(ElementTraits<T>::GetFormat());
	}

	template <typename T>
	inline T ElementReference::Get() const
	{
		return Get<T>(ElementTraits<T>::GetFormat());
	}

	template <typename T>
	T ConstElementReference::Get(ElementFormat format) const
	{
		static_assert(std::is_trivial_v<T>);

		T value;
		GetIndirect(&value, format);

		return value;
	}

	template <typename T>
	T ElementReference::Get(ElementFormat format) const
	{
		static_assert(std::is_trivial_v<T>);

		T value;
		GetIndirect(&value, format);

		return value;
	}

	template <typename T>
	inline void ElementReference::Set(T value) const
	{
		Set(value, ElementTraits<T>::GetFormat());
	}

	template <typename T>
	inline void ElementReference::Set(T value, ElementFormat format) const
	{
		SetIndirect(&value, format);
	}

	inline void ElementReference::Set(ConstElementReference ref) const
	{
		SetIndirect(ref.mPtr, ref.mFormat);
	}
}

#endif
