#ifndef Unicorn_Xr_detail_Parts_Bracket_hpp
#define Unicorn_Xr_detail_Parts_Bracket_hpp

#include <boost/qvm/vec.hpp>

#include "Cube.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Bracket :
		public MovableEntity
	{
		public:
			using Length = Geometry::Length;
			
			Bracket();
			explicit Bracket(Material material);
			explicit Bracket(Material material, Length width, Length height, Length thickness, Length depth);
			
			~Bracket();

			void SetWidth(Length width);
			void SetHeight(Length height);
			void SetThickness(Length thickness);
			void SetDepth(Length depth);
			
			void SetMaterial(detail::Material material);
		private:
			Length mWidth;
			Length mHeight;
			Length mThickness;
			Length mDepth;
			
			std::unique_ptr<Cube> mCube0;
			std::unique_ptr<Cube> mCubeX;
			std::unique_ptr<Cube> mCubeY;
	};
}

#endif
