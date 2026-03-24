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

#ifndef Krox_XrUi_Scenes_Elements_StructBuffer_hpp
#define Krox_XrUi_Scenes_Elements_StructBuffer_hpp

#include <memory>
#include <Kros/Utils/array_proxy.hpp>
#include <Kros/Utils/Pointers/fake_ptr.hpp>

#include "StructFormat.hpp"
#include "ElementReference.hpp"

namespace Kros::XrUi::Scenes
{
	class StructBuffer
	{
		public:
			class const_iterator;

			StructBuffer(StructFormat elementFormat, size_t elementCount);

			template <typename T, size_t L>
			StructBuffer(const std::array<T, L>& elements);

			ConstElementReference at(size_t i) const;
			ElementReference at(size_t i);

			const_iterator begin() const;
			const_iterator end() const;

			StructFormat GetElementFormat() const;
			size_t GetSize() const;
			std::byte* GetData();
			const std::byte* GetData() const;
			size_t GetElementCount() const;
			std::byte* GetElementPointer(size_t i);
			const std::byte* GetElementPointer(size_t i) const;

			Utils::array_view<const std::byte> GetBytes() const;

			template <typename T>
			Utils::array_proxy<T> GetView();

			template <typename T>
			Utils::array_proxy<const T> GetView() const;

			StructBuffer&& Reinterpret(StructFormat elementFormat) &&;
		private:
			StructFormat mElementFormat;
			size_t mElementCount;
			std::unique_ptr<std::byte[]> mData;
	};

	class StructBuffer::const_iterator
	{
		friend StructBuffer;

		public:
			bool operator ==(const_iterator rhs) const;
			bool operator !=(const_iterator rhs) const;

			ConstElementReference operator *() const;
			Utils::fake_ptr<ConstElementReference> operator ->() const;

			const_iterator& operator ++();
		private:
			const std::byte* mPointer;
			StructFormat mFormat;

			const_iterator(const StructBuffer* buffer, size_t index);
	};

	template <typename T, size_t L>
	inline StructBuffer::StructBuffer(const std::array<T, L>& elements) :
		StructBuffer(ElementTraits<T>::GetFormat(), L)
	{
		auto view = GetView<T>();

		for (size_t i = 0; i < L; ++i)
			view[i] = elements[i];
	}

	inline StructBuffer::const_iterator::const_iterator(const StructBuffer* buffer, size_t index) :
		mPointer(buffer->GetData() + buffer->mElementFormat.GetSizeInBytes() * index),
		mFormat(buffer->mElementFormat)
	{
	}

	inline bool StructBuffer::const_iterator::operator ==(const_iterator rhs) const
	{
		return
			(mPointer == rhs.mPointer) and
			(mFormat == rhs.mFormat);
	}

	inline bool StructBuffer::const_iterator::operator !=(const_iterator rhs) const
	{
		return !(*this == rhs);
	}

	inline ConstElementReference StructBuffer::const_iterator::operator *() const
	{
		return ConstElementReference(mPointer, mFormat);
	}

	inline Utils::fake_ptr<ConstElementReference> StructBuffer::const_iterator::operator ->() const
	{
		return Utils::fake_ptr<ConstElementReference>(**this);
	}

	inline StructBuffer::const_iterator& StructBuffer::const_iterator::operator ++()
	{
		mPointer += mFormat.GetSizeInBytes();
		return *this;
	}

	template <typename T>
	inline Utils::array_proxy<T> StructBuffer::GetView()
	{
		return Utils::array_proxy<T>(reinterpret_cast<T*>(mData.get()), mElementCount);
	}

	template <typename T>
	inline Utils::array_proxy<const T> StructBuffer::GetView() const
	{
		return Utils::array_proxy<const T>(reinterpret_cast<const T*>(mData.get()), mElementCount);
	}
}

#endif
