#ifndef Kros_XrUi_detail_Parts_InsideOutCube_hpp
#define Kros_XrUi_detail_Parts_InsideOutCube_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/MaterialHandle.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class InsideOutCube :
		public MovableEntity
	{
		public:
			explicit InsideOutCube(bool hasFront = true);
			explicit InsideOutCube(const Geometry::Size &size, bool hasFront = true);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			bool GetHasFront() const;
			void SetHasFront(bool hasFront);
			void SetMaterial(const Scenes::Material& material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			bool mHasFront;
			Scenes::MaterialHandle mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline const Geometry::Size &InsideOutCube::GetSize() const
	{
		return mSize;
	}

	inline void InsideOutCube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
}

#endif
