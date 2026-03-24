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

#ifndef Kros_XrUi_detail_ClipNode_hpp
#define Kros_XrUi_detail_ClipNode_hpp

#include <boost/qvm/mat.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"

namespace Kros::XrUi::detail
{
	class ClipNode
	{
		public:
			ClipNode(ClipNode *parent, const Geometry::Box &box);

			ClipNode *GetParent();
			const ClipNode *GetParent() const;
			void SetParent(ClipNode *parent);
			const Geometry::Box &GetBox() const;
			void SetBox(const Geometry::Box &box);
		private:
			ClipNode *mParent;
			//boost::qvm::mat<double, 4, 4> mTransformFromOriginUnitCube;
			Geometry::Box mBox;
	};

	inline ClipNode::ClipNode(ClipNode *parent, const Geometry::Box &box) :
		mParent(parent)
	{
		SetBox(box);
	}

	inline ClipNode *ClipNode::GetParent()
	{
		return mParent;
	}

	inline const ClipNode *ClipNode::GetParent() const
	{
		return mParent;
	}

	inline void ClipNode::SetParent(ClipNode *parent)
	{
		mParent = parent;
	}

	inline const Geometry::Box &ClipNode::GetBox() const
	{
		/*
		boost::qvm::vec<double, 3> xn, xp, yn, yp, zn, zp;
		xn = { -1,  0,  0 };
		xp = {  1,  0,  0 };
		yn = {  0, -1,  0 };
		yp = {  0,  1,  0 };
		zn = {  0,  0, -1 };
		zp = {  0,  0,  1 };

		const auto &transform = mTransformFromOriginUnitCube;

		boost::qvm::vec<double, 3> size;
		X(size) = mag(transform*xn - transform*xp);
		Y(size) = mag(transform*yn - transform*yp);
		Z(size) = mag(transform*zn - transform*zp);
		*/

		return mBox;
	}

	inline void ClipNode::SetBox(const Geometry::Box &box)
	{
		/*
		mTransformFromOriginUnitCube =
			box.Pose.GetSelfToParentTransformationMatrix() * diag_mat(XYZ1(box.Size));
		*/

		mBox = box;
	}
}

#endif
