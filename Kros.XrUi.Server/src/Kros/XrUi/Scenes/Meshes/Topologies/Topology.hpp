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

#ifndef Kros_XrUi_Scenes_Meshes_Topologies_Topology_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_Topology_hpp

#include <variant>

#include "TopologyType.hpp"
#include "LineList.hpp"
#include "TriangleList.hpp"

namespace Kros::XrUi::Scenes
{
	class Topology;

	template <typename T>
	const T& get(const Topology& obj);

	template <typename T>
	inline T& get(Topology& obj);

	template <typename T>
	const T* get_if(const Topology* obj);

	template <typename T>
	inline T* get_if(Topology* obj);

	class Topology
	{
		template <typename T>
		friend const T& Scenes::get(const Topology& obj);

		template <typename T>
		friend T& Scenes::get(Topology& obj);

		template <typename T>
		friend const T* Scenes::get_if(const Topology* obj);

		template <typename T>
		friend T* Scenes::get_if(Topology* obj);

		public:
			enum class Indexing :
				uint8_t
			{
				Unindexed		= 0,
				Hybrid			= 1,
				PurelyIndexed	= 2,
			};

			static Indexing GetIndexing(const StructFormat& pointFormat);

			Topology(LineList value);
			Topology(TriangleList value);

			template <typename T, size_t L>
			Topology(const std::array<Line<T>, L>& lines);

			template <typename T, size_t L>
			Topology(const std::array<Triangle<T>, L>& triangles);

			TopologyType GetType() const;
			Indexing GetIndexing() const;
			const StructBuffer& GetPointBuffer() const&;
			StructBuffer& GetPointBuffer() &;
			StructBuffer&& GetPointBuffer() &&;
		private:
			std::variant
			<
				LineList,
				TriangleList
			> mValue;
	};

	template <typename T>
	inline const T& get(const Topology& obj)
	{
		return std::get<T>(obj.mValue);
	}

	template <typename T>
	inline T& get(Topology& obj)
	{
		return std::get<T>(obj.mValue);
	}

	template <typename T>
	inline const T* get_if(const Topology* obj)
	{
		return std::get_if<T>(&obj->mValue);
	}

	template <typename T>
	inline T* get_if(Topology* obj)
	{
		return std::get_if<T>(&obj->mValue);
	}

	inline Topology::Topology(LineList value) :
		mValue(std::move(value))
	{
	}

	inline Topology::Topology(TriangleList value) :
		mValue(std::move(value))
	{
	}

	template <typename T, size_t L>
	inline Topology::Topology(const std::array<Line<T>, L>& lines) :
		Topology(LineList(lines))
	{
	}

	template <typename T, size_t L>
	inline Topology::Topology(const std::array<Triangle<T>, L>& triangles) :
		Topology(TriangleList(triangles))
	{
	}

	inline TopologyType Topology::GetType() const
	{
		return std::visit([](const auto& obj) { return obj.Type; }, mValue);
	}

	inline Topology::Indexing Topology::GetIndexing(const StructFormat& pointFormat)
	{
		const auto& pointFields = pointFormat.GetFields();

		for (const auto& field : pointFields)
		{
			if (field.Attribute == Attribute::VertexIndex)
			{
				if (pointFields.size() != 1)
					return Topology::Indexing::Hybrid;
				else
					return Topology::Indexing::PurelyIndexed;
			}
		}

		return Topology::Indexing::Unindexed;
	}

	inline Topology::Indexing Topology::GetIndexing() const
	{
		return GetIndexing(GetPointBuffer().GetElementFormat());
	}

	inline const StructBuffer& Topology::GetPointBuffer() const&
	{
		return std::visit([](const auto& obj) -> const StructBuffer& { return obj.GetPointBuffer(); }, mValue);
	}

	inline StructBuffer& Topology::GetPointBuffer() &
	{
		return std::visit([](auto& obj) -> StructBuffer& { return obj.GetPointBuffer(); }, mValue);
	}

	inline StructBuffer&& Topology::GetPointBuffer() &&
	{
		return std::visit([](auto&& obj) -> StructBuffer&& { return std::move(obj).GetPointBuffer(); }, std::move(mValue));
	}
}

#endif
