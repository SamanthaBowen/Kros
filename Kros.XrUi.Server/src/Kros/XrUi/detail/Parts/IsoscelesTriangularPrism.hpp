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

#ifndef Kros_XrUi_detail_Parts_IsoscelesTriangularPrism_hpp
#define Kros_XrUi_detail_Parts_IsoscelesTriangularPrism_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class IsoscelesTriangularPrism :
		public MovableEntity
	{
		public:
			IsoscelesTriangularPrism();
			explicit IsoscelesTriangularPrism(Geometry::Size size);

			Geometry::Size GetSize() const;
			void SetSize(Geometry::Size size);
			void SetWidth(Geometry::Length width);
			void SetHeight(Geometry::Length height);
			void SetThickness(Geometry::Length thickness);
			void SetMaterial(const Scenes::Material& material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Scenes::MaterialHandle mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline Geometry::Size IsoscelesTriangularPrism::GetSize() const
	{
		return mSize;
	}
}

#endif
