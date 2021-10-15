#ifndef Kros_XrUi_detail_Parts_WireCube_hpp
#define Kros_XrUi_detail_Parts_WireCube_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class WireCube :
		public MovableEntity
	{
		public:
			WireCube();
			explicit WireCube(const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			void SetMaterial(const Scenes::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Utils::poly_any<Scenes::Material> mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline const Geometry::Size &WireCube::GetSize() const
	{
		return mSize;
	}

	inline void WireCube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
}

#endif
