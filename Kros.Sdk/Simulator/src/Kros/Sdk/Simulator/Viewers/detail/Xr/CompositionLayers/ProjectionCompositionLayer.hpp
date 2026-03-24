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

#ifndef Xr_Events_ProjectionCompositionLayer_hpp
#define Xr_Events_ProjectionCompositionLayer_hpp

#include <vector>
#include <openxr/openxr.h>

#include "ProjectionView.hpp"
#include "../CompositionLayer.hpp"

namespace Xr
{
	class ProjectionCompositionLayer :
		public CompositionLayer
	{
		public:
			ProjectionCompositionLayer(CompositionLayerFlags flags, XrSpace space);
			
			virtual operator const XrCompositionLayerBaseHeader &() const override final;
			constexpr operator const XrCompositionLayerProjection &() const;
			
			virtual XrStructureType GetType() const override final;
			
			virtual const void *GetNext() const override final;
			virtual void SetNext(const void *next) override final;
			
			virtual CompositionLayerFlags GetFlags() const override final;
			virtual void SetFlags(CompositionLayerFlags flags) override final;
			
			virtual XrSpace GetSpace() const override final;
			virtual void SetSpace(XrSpace space) override final;
			
			template <typename... Args>
			void AddView(Args &&... args);
		private:
			XrCompositionLayerProjection mInternal;
			std::vector<ProjectionView> mViews;
	};
	
	inline ProjectionCompositionLayer::ProjectionCompositionLayer(CompositionLayerFlags flags, XrSpace space) :
		mInternal { XR_TYPE_COMPOSITION_LAYER_PROJECTION }
	{
		SetNext(nullptr);
		SetFlags(flags);
		SetSpace(space);
		mInternal.viewCount = mViews.size();
		mInternal.views = reinterpret_cast<const XrCompositionLayerProjectionView *>(mViews.data());
	}
	
	inline ProjectionCompositionLayer::operator const XrCompositionLayerBaseHeader &() const
	{
		return *reinterpret_cast<const XrCompositionLayerBaseHeader *>(&mInternal);
	}
	
	inline constexpr ProjectionCompositionLayer::operator const XrCompositionLayerProjection &() const
	{
		return mInternal;
	}
	
	inline XrStructureType ProjectionCompositionLayer::GetType() const
	{
		return mInternal.type;
	}
	
	inline const void *ProjectionCompositionLayer::GetNext() const
	{
		return mInternal.next;
	}
	
	inline void ProjectionCompositionLayer::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline CompositionLayerFlags ProjectionCompositionLayer::GetFlags() const
	{
		return mInternal.layerFlags;
	}
	
	inline void ProjectionCompositionLayer::SetFlags(CompositionLayerFlags flags)
	{
		mInternal.layerFlags = flags;
	}
	
	inline XrSpace ProjectionCompositionLayer::GetSpace() const
	{
		return mInternal.space;
	}
	
	inline void ProjectionCompositionLayer::SetSpace(XrSpace space)
	{
		mInternal.space = space;
	}
	
	template <typename... Args>
	inline void ProjectionCompositionLayer::AddView(Args &&... args)
	{
		mViews.emplace_back(std::forward<Args>(args)...);
		mInternal.viewCount = mViews.size();
		mInternal.views = reinterpret_cast<const XrCompositionLayerProjectionView *>(mViews.data());
	}
}

#endif
