#ifndef Unicorn_Xr_detail_ClipNode_hpp
#define Unicorn_Xr_detail_ClipNode_hpp

#include <boost/qvm/mat.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"

namespace Unicorn
{
namespace Xr
{
namespace detail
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
}
}

#endif
