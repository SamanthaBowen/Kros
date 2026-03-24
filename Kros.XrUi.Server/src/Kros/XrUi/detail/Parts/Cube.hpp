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

#ifndef Kros_XrUi_detail_Parts_Cube_hpp
#define Kros_XrUi_detail_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/MaterialHandle.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube :
		public MovableEntity
	{
		public:
			explicit Cube();
			explicit Cube(Geometry::Size size);
			explicit Cube(Geometry::Size size, const Scenes::Material &material);
			explicit Cube(const Scenes::Material& material);
			
			explicit Cube
			(
				Geometry::Length width, Geometry::Length height, Geometry::Length depth
			);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			void SetWidth(Geometry::Length width);
			void SetHeight(Geometry::Length height);
			void SetDepth(Geometry::Length depth);

			void SetMaterial(const Scenes::Material& material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Scenes::MaterialHandle mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline Cube::Cube(Geometry::Length width, Geometry::Length height, Geometry::Length depth) :
		Cube({ width, height, depth })
	{
	}
	
	inline const Geometry::Size &Cube::GetSize() const
	{
		return mSize;
	}

	inline void Cube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
	
	inline void Cube::SetWidth(Geometry::Length width)
	{
		const auto size = GetSize();
		
		SetSize(width, Y(size), Z(size));
	}
	
	inline void Cube::SetHeight(Geometry::Length height)
	{
		const auto size = GetSize();
		
		SetSize(X(size), height, Z(size));
	}
	
	inline void Cube::SetDepth(Geometry::Length depth)
	{
		const auto size = GetSize();
		
		SetSize(X(size), Y(size), depth);
	}
}

#endif
