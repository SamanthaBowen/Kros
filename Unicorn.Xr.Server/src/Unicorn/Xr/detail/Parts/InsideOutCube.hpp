#ifndef Unicorn_Xr_detail_Parts_InsideOutCube_hpp
#define Unicorn_Xr_detail_Parts_InsideOutCube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

#include "Proxy.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class InsideOutCube :
		public MovableEntity
	{
		public:
			InsideOutCube();
			explicit InsideOutCube(Material material);
			explicit InsideOutCube(Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			detail::Material GetMaterial() const;
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			Material mMaterial;

			std::unique_ptr<Proxy> mProxy;
	};

	inline const Geometry::Size &InsideOutCube::GetSize() const
	{
		return mSize;
	}

	inline void InsideOutCube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}

	inline detail::Material InsideOutCube::GetMaterial() const
	{
		return mMaterial;
	}
}

#endif
