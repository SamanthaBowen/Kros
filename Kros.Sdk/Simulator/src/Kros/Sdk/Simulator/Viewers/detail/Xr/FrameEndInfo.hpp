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

#ifndef Xr_FrameEndInfo_hpp
#define Xr_FrameEndInfo_hpp

#include <memory>
#include <openxr/openxr.h>

#include "CompositionLayer.hpp"
#include "Time.hpp"

namespace Xr
{
	class FrameEndInfo
	{
		public:
			FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode);
			FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode, std::vector<std::unique_ptr<CompositionLayer>> layers);
			
			constexpr operator const XrFrameEndInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr Time GetDisplayTime() const;
			constexpr void SetDisplayTime(Time displayTime);
			
			constexpr EnvironmentBlendMode GetEnvironmentBlendMode() const;
			constexpr void SetEnvironmentBlendMode(EnvironmentBlendMode environmentBlendMode);
			
			void AddLayer(std::unique_ptr<CompositionLayer> layer);
		private:
			XrFrameEndInfo mInternal;
			std::vector<std::unique_ptr<CompositionLayer>> mLayers;
			std::vector<const XrCompositionLayerBaseHeader *> mLayerPtrs;
	};
	
	inline FrameEndInfo::FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode) :
		mInternal({ XR_TYPE_FRAME_END_INFO })
	{
		SetNext(nullptr);
		SetDisplayTime(displayTime);
		SetEnvironmentBlendMode(environmentBlendMode);
		mInternal.layerCount = mLayerPtrs.size();
		mInternal.layers = mLayerPtrs.data();
	}
	
	inline FrameEndInfo::FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode, std::vector<std::unique_ptr<CompositionLayer>> layers) :
		mInternal({ XR_TYPE_FRAME_END_INFO }),
		mLayers(std::move(layers))
	{
		SetNext(nullptr);
		SetDisplayTime(displayTime);
		SetEnvironmentBlendMode(environmentBlendMode);
		
		for (const auto &layer : mLayers)
			mLayerPtrs.push_back(&(const XrCompositionLayerBaseHeader &)(*layer));
		
		mInternal.layerCount = mLayerPtrs.size();
		mInternal.layers = mLayerPtrs.data();
	}
	
	inline constexpr FrameEndInfo::operator const XrFrameEndInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameEndInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameEndInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Time FrameEndInfo::GetDisplayTime() const
	{
		return mInternal.displayTime;
	}
	
	inline constexpr void FrameEndInfo::SetDisplayTime(Time displayTime)
	{
		mInternal.displayTime = displayTime;
	}
	
	inline constexpr EnvironmentBlendMode FrameEndInfo::GetEnvironmentBlendMode() const
	{
		return mInternal.environmentBlendMode;
	}
	
	inline constexpr void FrameEndInfo::SetEnvironmentBlendMode(EnvironmentBlendMode environmentBlendMode)
	{
		mInternal.environmentBlendMode = environmentBlendMode;
	}
	
	inline void FrameEndInfo::AddLayer(std::unique_ptr<CompositionLayer> layer)
	{
		const XrCompositionLayerBaseHeader *layerPtr = &(const XrCompositionLayerBaseHeader &)(*layer);
		mLayers.push_back(std::move(layer));
		mLayerPtrs.push_back(layerPtr);
		
		mInternal.layerCount = mLayerPtrs.size();
		mInternal.layers = mLayerPtrs.data();
	}
}

#endif
