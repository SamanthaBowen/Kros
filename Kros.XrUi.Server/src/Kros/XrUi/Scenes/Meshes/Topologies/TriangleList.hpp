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

#ifndef Kros_XrUi_Scenes_Meshes_Topologies_TriangleList_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_TriangleList_hpp

#include "Kros/XrUi/Scenes/Elements/StructBuffer.hpp"

#include "TopologyType.hpp"
#include "Triangle.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	class TriangleListView;

	class TriangleList
	{
		public:
			inline static constexpr const TopologyType Type = TopologyType::TriangleList;

			TriangleList(StructBuffer pointBuffer);
			TriangleList(StructFormat pointFormat, size_t triangleCount);

			template <typename T, size_t L>
			TriangleList(const std::array<Triangle<T>, L>& triangles);

			StructFormat GetPointFormat() const;
			size_t GetPointCount() const;
			size_t GetCount() const;

			const StructBuffer &GetPointBuffer() const&;
			StructBuffer &GetPointBuffer() &;
			StructBuffer &&GetPointBuffer() &&;

			template <typename T>
			TriangleListView<T> GetView();

			template <typename T>
			TriangleListView<const T> GetView() const;

			bool GetIsIndexed() const;
		private:
			StructBuffer mPoints;
	};

	template <typename T>
	class TriangleListView
	{
		public:
			TriangleListView(StructBuffer &buffer);

			T& operator [](size_t i);
			const T& operator [](size_t i) const;

			T& at(size_t i);
			const T& at(size_t i) const;

			T* data();
			const T* data() const;

			size_t size() const;
		private:
			StructBuffer *mBuffer;
	};

	template <typename T>
	class TriangleListView<const T>
	{
		public:
			TriangleListView(const StructBuffer &buffer);

			const T& operator [](size_t i) const;
			const T& at(size_t i) const;
			const T* data() const;
			size_t size() const;
		private:
			const StructBuffer *mBuffer;
	};

	template <typename T, size_t L>
	inline TriangleList::TriangleList(const std::array<Triangle<T>, L>& triangles) :
		TriangleList(ElementTraits<T>::GetFormat(), L)
	{
		auto view = mPoints.GetView<T>();

		for (size_t t = 0; t < L; ++t)
		{
			view[3*t + 0] = triangles[t].Points[0];
			view[3*t + 1] = triangles[t].Points[1];
			view[3*t + 2] = triangles[t].Points[2];
		}
	}

	template <typename T>
	inline TriangleListView<T> TriangleList::GetView()
	{
		return TriangleListView<T>(*this);
	}

	template <typename T>
	inline TriangleListView<const T> TriangleList::GetView() const
	{
		return TriangleListView<const T>(*this);
	}

	template <typename T>
	inline TriangleListView<T>::TriangleListView(StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<typename T::Point>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline TriangleListView<const T>::TriangleListView(const StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<typename T::Point>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline T& TriangleListView<T>::operator [](size_t i)
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 3));
	}

	template <typename T>
	inline const T& TriangleListView<T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 3));
	}

	template <typename T>
	inline const T& TriangleListView<const T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 3));
	}

	template <typename T>
	inline T& TriangleListView<T>::at(size_t i)
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& TriangleListView<T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& TriangleListView<const T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline T* TriangleListView<T>::data()
	{
		return reinterpret_cast<T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* TriangleListView<T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* TriangleListView<const T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline size_t TriangleListView<T>::size() const
	{
		return mBuffer->GetElementCount() / 3;
	}

	template <typename T>
	inline size_t TriangleListView<const T>::size() const
	{
		return mBuffer->GetElementCount() / 3;
	}
}

#endif
