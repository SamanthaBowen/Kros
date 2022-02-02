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
			void SetMaterial(const Scenes::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Utils::poly_any<Scenes::Material> mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline Geometry::Size IsoscelesTriangularPrism::GetSize() const
	{
		return mSize;
	}
}

#endif
