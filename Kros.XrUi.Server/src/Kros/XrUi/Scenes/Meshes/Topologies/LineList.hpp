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

#ifndef Kros_XrUi_Scenes_Meshes_Topologies_LineList_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_LineList_hpp

#include "Kros/XrUi/Scenes/Elements/StructBuffer.hpp"

#include "TopologyType.hpp"
#include "Line.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	class LineListView;

	class LineList
	{
		public:
			inline static constexpr const TopologyType Type = TopologyType::LineList;

			LineList(StructBuffer pointBuffer);
			LineList(StructFormat pointFormat, size_t lineCount);

			template <typename T, size_t L>
			LineList(const std::array<Line<T>, L>& line);

			StructFormat GetPointFormat() const;
			size_t GetPointCount() const;
			size_t GetCount() const;

			const StructBuffer &GetPointBuffer() const&;
			StructBuffer &GetPointBuffer() &;
			StructBuffer &&GetPointBuffer() &&;

			template <typename T>
			LineListView<T> GetView();

			template <typename T>
			LineListView<const T> GetView() const;

			bool GetIsIndexed() const;
		private:
			StructBuffer mPoints;
	};

	template <typename T>
	class LineListView
	{
		public:
			LineListView(StructBuffer &buffer);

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
	class LineListView<const T>
	{
		public:
			LineListView(const StructBuffer &buffer);

			const T& operator [](size_t i) const;
			const T& at(size_t i) const;
			const T* data() const;
			size_t size() const;
		private:
			const StructBuffer *mBuffer;
	};

	template <typename T, size_t L>
	inline LineList::LineList(const std::array<Line<T>, L>& lines) :
		LineList(ElementTraits<T>::GetFormat(), L)
	{
		auto view = mPoints.GetView<T>();

		for (size_t l = 0; l < L; ++l)
		{
			view[2*l + 0] = lines[l].Points[0];
			view[2*l + 1] = lines[l].Points[1];
		}
	}

	template <typename T>
	inline LineListView<T> LineList::GetView()
	{
		return LineListView<T>(*this);
	}

	template <typename T>
	inline LineListView<const T> LineList::GetView() const
	{
		return LineListView<const T>(*this);
	}

	template <typename T>
	inline LineListView<T>::LineListView(StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<typename T::Point>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline LineListView<const T>::LineListView(const StructBuffer &buffer) :
		mBuffer(&buffer)
	{
		if (ElementTraits<typename T::Point>::Format != mBuffer->GetElementFormat())
			throw std::logic_error("Element format mismatch.");
	}

	template <typename T>
	inline T& LineListView<T>::operator [](size_t i)
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 2));
	}

	template <typename T>
	inline const T& LineListView<T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 2));
	}

	template <typename T>
	inline const T& LineListView<const T>::operator [](size_t i) const
	{
		return *reinterpret_cast<T*>(mBuffer->GetElementPointer(i * 2));
	}

	template <typename T>
	inline T& LineListView<T>::at(size_t i)
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& LineListView<T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline const T& LineListView<const T>::at(size_t i) const
	{
		if (i < size())
			return (*this)[i];
		else
			throw std::out_of_range("Out of range.");
	}

	template <typename T>
	inline T* LineListView<T>::data()
	{
		return reinterpret_cast<T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* LineListView<T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline const T* LineListView<const T>::data() const
	{
		return reinterpret_cast<const T*>(mBuffer->GetData());
	}

	template <typename T>
	inline size_t LineListView<T>::size() const
	{
		return mBuffer->GetElementCount() / 2;
	}

	template <typename T>
	inline size_t LineListView<const T>::size() const
	{
		return mBuffer->GetElementCount() / 2;
	}
}

#endif
