#ifndef Unicorn_Xr_detail_Parts_Cube_hpp
#define Unicorn_Xr_detail_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/detail/Material.hpp"

#include "Proxy.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube :
		public MovableEntity
	{
		public:
			Cube();
			explicit Cube(Material material, bool hasFront = true);
			explicit Cube(Material material, const Geometry::Size &size, bool hasFront = true);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			bool GetHasFront() const;
			void SetHasFront(bool hasFront);
			void SetMaterial(detail::Material material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			bool mHasFront;
			Material mMaterial;

			std::unique_ptr<Proxy> mProxy;
	};

	inline const Geometry::Size &Cube::GetSize() const
	{
		return mSize;
	}

	inline void Cube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
}

#endif
