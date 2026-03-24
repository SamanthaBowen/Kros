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

#ifndef Kros_XrUi_Widgets_Boxings_detail_Face_hpp
#define Kros_XrUi_Widgets_Boxings_detail_Face_hpp

#include <memory>

#include "Kros/XrUi/detail/Parts/InsideOutCube.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Styling/Axis.hpp"

#include "FramePiece.hpp"

namespace Kros::XrUi::Widgets::detail
{
	class Corner;
	class Edge;

	class Face :
		public FramePiece
	{
		public:
			Face(Styling::Axis axis, bool position);

			virtual Mode GetMode() const override;
			virtual void SetMode(Mode mode) override;

			boost::qvm::vec<Geometry::Length, 2> GetWidthAndHeight() const;
			void SetWidthAndHeight(const boost::qvm::vec<Geometry::Length, 2> &widthAndHeight);
			void SetWidthAndHeight(Geometry::Length width, Geometry::Length height);
		protected:
			virtual void HandleIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed) override;
		private:
			struct
			{
				Styling::Axis Axis;
				bool Position;
			}
			mPosition;
			
			boost::qvm::vec<Geometry::Length, 2> mSize;
			Mode mMode;
			std::unique_ptr<XrUi::detail::Parts::InsideOutCube> mInner;
			std::unique_ptr<XrUi::detail::Parts::Cube> mOuter;

			/*
			std::weak_ptr<Corner> mCornerX0Y0;
			std::weak_ptr<Corner> mCornerX0Y1;
			std::weak_ptr<Corner> mCornerX1Y0;
			std::weak_ptr<Corner> mCornerX1Y1;

			std::weak_ptr<Corner> mEdgeX0;
			std::weak_ptr<Corner> mEdgeX1;
			std::weak_ptr<Corner> mEdgeY0;
			std::weak_ptr<Corner> mEdgeY1;
			*/

			Geometry::Length GetOuterThickness() const;

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			void UpdateModel();
			void UpdateParts();
			void UpdateMaterial();
	};

	inline void Face::SetWidthAndHeight(Geometry::Length width, Geometry::Length height)
	{
		SetWidthAndHeight({ width, height });
	}
}

#include "Corner.hpp"
#include "Edge.hpp"

#endif
