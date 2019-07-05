#ifndef Unicorn_Xr_detail_Parts_WireCube_hpp
#define Unicorn_Xr_detail_Parts_WireCube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

#include "Proxy.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class WireCube :
		public MovableEntity
	{
		public:
			explicit WireCube(detail::Material material);
			explicit WireCube(detail::Material material, const Geometry::Size &size);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			detail::Material mMaterial;

			std::unique_ptr<Proxy> mProxy;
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
