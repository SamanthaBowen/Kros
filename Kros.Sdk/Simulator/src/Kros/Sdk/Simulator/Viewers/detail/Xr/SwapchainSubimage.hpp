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

#ifndef Xr_SwapchainSubimage_hpp
#define Xr_SwapchainSubimage_hpp

#include <openxr/openxr.h>
#include <boost/qvm/vec.hpp>

namespace Xr
{
	class SwapchainSubimage
	{
		public:
			constexpr SwapchainSubimage(XrSwapchainSubImage internal);
			constexpr SwapchainSubimage(XrSwapchain swapchain, const XrRect2Di &rectangle, uint32_t arrayIndex);
			SwapchainSubimage(XrSwapchain swapchain, const boost::qvm::vec<int32_t, 2> &extent);
			
			constexpr operator XrSwapchainSubImage &();
			constexpr operator const XrSwapchainSubImage &() const;
			
			constexpr XrSwapchain GetSwapchain() const;
			constexpr void SetSwapchain(XrSwapchain swapchain);
			
			constexpr XrRect2Di GetRectangle() const;
			constexpr void SetRectangle(const XrRect2Di &rectangle);
			
			constexpr uint32_t GetArrayIndex() const;
			constexpr void SetArrayIndex(uint32_t arrayIndex);
		private:
			XrSwapchainSubImage mInternal;
	};
	
	inline constexpr SwapchainSubimage::SwapchainSubimage(XrSwapchainSubImage internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr SwapchainSubimage::SwapchainSubimage(XrSwapchain swapchain, const XrRect2Di &rectangle, uint32_t arrayIndex) :
		mInternal({ swapchain, rectangle, arrayIndex })
	{
	}
	
	inline SwapchainSubimage::SwapchainSubimage(XrSwapchain swapchain, const boost::qvm::vec<int32_t, 2> &extent) :
		SwapchainSubimage(swapchain, XrRect2Di { { 0, 0 }, { X(extent), Y(extent) } }, 0)
	{
	}
	
	inline constexpr SwapchainSubimage::operator XrSwapchainSubImage &()
	{
		return mInternal;
	}
	
	inline constexpr SwapchainSubimage::operator const XrSwapchainSubImage &() const
	{
		return mInternal;
	}
	
	inline constexpr XrSwapchain SwapchainSubimage::GetSwapchain() const
	{
		return mInternal.swapchain;
	}
	
	inline constexpr void SwapchainSubimage::SetSwapchain(XrSwapchain swapchain)
	{
		mInternal.swapchain = swapchain;
	}
	
	inline constexpr XrRect2Di SwapchainSubimage::GetRectangle() const
	{
		return mInternal.imageRect;
	}
	
	inline constexpr void SwapchainSubimage::SetRectangle(const XrRect2Di &rectangle)
	{
		mInternal.imageRect = rectangle;
	}
	
	inline constexpr uint32_t SwapchainSubimage::GetArrayIndex() const
	{
		return mInternal.imageArrayIndex;
	}
	
	inline constexpr void SwapchainSubimage::SetArrayIndex(uint32_t arrayIndex)
	{
		mInternal.imageArrayIndex = arrayIndex;
	}
}

#endif
