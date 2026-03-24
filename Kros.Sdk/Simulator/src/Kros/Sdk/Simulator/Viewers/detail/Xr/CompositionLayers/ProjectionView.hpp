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

#ifndef Xr_Events_ProjectionView_hpp
#define Xr_Events_ProjectionView_hpp

#include <openxr/openxr.h>

#include "../SwapchainSubimage.hpp"
#include "../View.hpp"

namespace Xr
{
	class ProjectionView
	{
		public:
			constexpr ProjectionView(const View &locatedView, const SwapchainSubimage &subimage);
			
			constexpr operator XrCompositionLayerProjectionView &();
			constexpr operator const XrCompositionLayerProjectionView &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr Pose GetPose() const;
			constexpr void SetPose(const Pose &pose);
			
			constexpr Fov GetFov() const;
			constexpr void SetFov(Fov fov);
			
			constexpr SwapchainSubimage GetSubimage() const;
			constexpr void SetSubimage(const SwapchainSubimage &subimage);
		private:
			XrCompositionLayerProjectionView mInternal;
	};
	
	static_assert(sizeof(ProjectionView) == sizeof(XrCompositionLayerProjectionView));
	
	inline constexpr ProjectionView::ProjectionView(const View &locatedView, const SwapchainSubimage &subimage) :
		mInternal { XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW }
	{
		SetNext(nullptr);
		mInternal.pose = ((const XrView &)(locatedView)).pose;
		mInternal.fov = ((const XrView &)(locatedView)).fov;
		SetSubimage(subimage);
	}
	
	inline constexpr ProjectionView::operator XrCompositionLayerProjectionView &()
	{
		return mInternal;
	}
	
	inline constexpr ProjectionView::operator const XrCompositionLayerProjectionView &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *ProjectionView::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ProjectionView::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Pose ProjectionView::GetPose() const
	{
		return mInternal.pose;
	}
	
	inline constexpr void ProjectionView::SetPose(const Pose &pose)
	{
		mInternal.pose = pose;
	}
	
	inline constexpr Fov ProjectionView::GetFov() const
	{
		return mInternal.fov;
	}
	
	inline constexpr void ProjectionView::SetFov(Fov fov)
	{
		mInternal.fov = fov;
	}
	
	inline constexpr SwapchainSubimage ProjectionView::GetSubimage() const
	{
		return mInternal.subImage;
	}
	
	inline constexpr void ProjectionView::SetSubimage(const SwapchainSubimage &subimage)
	{
		mInternal.subImage = subimage;
	}
}

#endif
