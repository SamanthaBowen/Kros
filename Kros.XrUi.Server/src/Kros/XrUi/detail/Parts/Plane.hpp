#ifndef Kros_XrUi_detail_Parts_Plane_hpp
#define Kros_XrUi_detail_Parts_Plane_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/XrUi/MovableEntity.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshInstance.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Plane :
		public MovableEntity
	{
		public:
			explicit Plane(bool isDoubleSided);
			explicit Plane(boost::qvm::vec<Geometry::Length, 2> size, bool isDoubleSided);

			const boost::qvm::vec<Geometry::Length, 2> &GetSize() const;
			void SetSize(const boost::qvm::vec<Geometry::Length, 2> &size);
			void SetSize(Geometry::Length width, Geometry::Length height);

			bool GetIsDoubleSided() const;
			void SetIsDoubleSided(bool isDoubleSided);

			void SetMaterial(const Scenes::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			bool mIsDoubleSided;
			boost::qvm::vec<Geometry::Length, 2> mSize;
			Utils::poly_any<Scenes::Material> mMaterial;
			std::unique_ptr<Scenes::MeshInstance> mMeshInstance;
	};

	inline const boost::qvm::vec<Geometry::Length, 2> &Plane::GetSize() const
	{
		return mSize;
	}

	inline void Plane::SetSize(Geometry::Length width, Geometry::Length height)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 2>{ width, height });
	}

	inline bool Plane::GetIsDoubleSided() const
	{
		return mIsDoubleSided;
	}
}

#endif
