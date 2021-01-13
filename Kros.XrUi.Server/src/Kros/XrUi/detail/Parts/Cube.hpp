#ifndef Unicorn_Xr_detail_Parts_Cube_hpp
#define Unicorn_Xr_detail_Parts_Cube_hpp

#include <boost/qvm/vec.hpp>

#include "Unicorn/Xr/MovableEntity.hpp"
#include "Unicorn/Xr/Styling/Material.hpp"

#include "Proxy.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube :
		public MovableEntity
	{
		public:
			explicit Cube(bool hasFront = true);
			explicit Cube(const Geometry::Size &size, bool hasFront = true);
			explicit Cube(const Geometry::Size &size, const Styling::Material &material);
			
			explicit Cube
			(
				Geometry::Length width, Geometry::Length height, Geometry::Length depth,
				bool hasFront = true
			);

			const Geometry::Size &GetSize() const;
			void SetSize(const Geometry::Size &size);
			void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);
			void SetWidth(Geometry::Length width);
			void SetHeight(Geometry::Length height);
			void SetDepth(Geometry::Length depth);
			
			bool GetHasFront() const;
			void SetHasFront(bool hasFront);
			
			void SetMaterial(const Styling::Material &material);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			Geometry::Size mSize;
			bool mHasFront;

			std::unique_ptr<Proxy> mProxy;
	};

	inline Cube::Cube(Geometry::Length width, Geometry::Length height, Geometry::Length depth, bool hasFront) :
		Cube({ width, height, depth }, hasFront)
	{
	}
	
	inline const Geometry::Size &Cube::GetSize() const
	{
		return mSize;
	}

	inline void Cube::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
	{
		SetSize(boost::qvm::vec<Geometry::Length, 3>{width, height, depth});
	}
	
	inline void Cube::SetWidth(Geometry::Length width)
	{
		const auto size = GetSize();
		
		SetSize(width, Y(size), Z(size));
	}
	
	inline void Cube::SetHeight(Geometry::Length height)
	{
		const auto size = GetSize();
		
		SetSize(X(size), height, Z(size));
	}
	
	inline void Cube::SetDepth(Geometry::Length depth)
	{
		const auto size = GetSize();
		
		SetSize(X(size), Y(size), depth);
	}
}

#endif
