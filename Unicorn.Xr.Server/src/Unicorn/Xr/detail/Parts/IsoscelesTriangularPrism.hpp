#ifndef Unicorn_Xr_detail_Parts_IsoscelesTriangularPrism_hpp
#define Unicorn_Xr_detail_Parts_IsoscelesTriangularPrism_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/Styling/Material.hpp"

#include "Proxy.hpp"

namespace Unicorn::Xr::detail::Parts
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
			void SetMaterial(const Styling::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;

			std::unique_ptr<Proxy> mProxy;
	};

	inline const Geometry::Size &IsoscelesTriangularPrism::GetSize() const
	{
		return mSize;
	}
}

#endif
