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
			explicit IsoscelesTriangularPrism(const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetHeight(Geometry::Length height);
			void SetWidth(Geometry::Length width);
			void SetThickness(Geometry::Length thickness);
			void SetMaterial(const Scenes::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Utils::poly_any<Scenes::Material> mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline const Geometry::Size &IsoscelesTriangularPrism::GetSize() const
	{
		return mSize;
	}
}

#endif
