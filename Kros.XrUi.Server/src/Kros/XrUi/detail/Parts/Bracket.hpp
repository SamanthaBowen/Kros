/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_detail_Parts_Bracket_hpp
#define Kros_XrUi_detail_Parts_Bracket_hpp

#include <boost/qvm/vec.hpp>

#include "Cube.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Bracket :
		public MovableEntity
	{
		public:
			using Length = Geometry::Length;
			
			Bracket();
			explicit Bracket(Length width, Length height, Length thickness, Length depth);
			
			~Bracket();

			void SetWidth(Length width);
			void SetHeight(Length height);
			void SetThickness(Length thickness);
			void SetDepth(Length depth);
			
			void SetMaterial(const Scenes::Material &material);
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
