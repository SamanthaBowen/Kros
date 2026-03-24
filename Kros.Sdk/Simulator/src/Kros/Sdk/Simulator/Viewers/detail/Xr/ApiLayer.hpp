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

#ifndef Xr_ApiLayer_hpp
#define Xr_ApiLayer_hpp

#include <string_view>
#include <openxr/openxr.h>

#include "Extension.hpp"
#include "Result.hpp"
#include "Version.hpp"

namespace Xr
{
	class ApiLayer
	{
		public:
			ApiLayer(const XrApiLayerProperties &internal);
			
			operator const XrApiLayerProperties &() const;
			
			constexpr std::string_view GetName() const;
			constexpr Version GetSpecificationVersion() const;
			constexpr uint32_t GetLayerVersion() const;
			constexpr std::string_view GetDescription() const;
			
			std::vector<Extension> GetExtensions(Result &result) const;
			std::vector<Extension> GetExtensions() const;
		private:
			XrApiLayerProperties mInternal;
	};
	
	inline std::vector<ApiLayer> GetApiLayers(Result &result)
	{
		uint32_t count;
		auto result0 = xrEnumerateApiLayerProperties(0, &count, nullptr);
		
		if (result0 != XR_SUCCESS)
		{
			result = result0;
			return std::vector<ApiLayer>();
		}
		
		std::vector<XrApiLayerProperties> apiLayers(count, { XR_TYPE_API_LAYER_PROPERTIES });
		auto result1 = xrEnumerateApiLayerProperties(apiLayers.size(), &count, apiLayers.data());
		
		if (result1 != XR_SUCCESS)
		{
			result = result1;
			return std::vector<ApiLayer>();
		}
		
		result = result1;
		return std::vector<ApiLayer>(apiLayers.begin(), apiLayers.end());
	}
	
	inline std::vector<ApiLayer> GetApiLayers()
	{
		Result result;
		auto apiLayers = GetApiLayers(result);
		
		if (result != XR_SUCCESS)
			throw std::system_error(make_error_code(result));
		
		return apiLayers;
	}
	
	inline std::vector<Extension> GetApiLayerExtensions(std::string apiLayerName, Result &result)
	{
		return detail::EnumerateStructs<Extension, XrExtensionProperties, xrEnumerateInstanceExtensionProperties, XR_TYPE_EXTENSION_PROPERTIES>(result, apiLayerName.c_str());
	}
	
	inline std::vector<Extension> GetApiLayerExtensions(std::string apiLayerName)
	{
		Result result;
		auto extensions = GetApiLayerExtensions(apiLayerName, result);
		
		if (result != XR_SUCCESS)
			throw std::system_error(make_error_code(result));
		
		return extensions;
	}
	
	inline ApiLayer::ApiLayer(const XrApiLayerProperties &internal) :
		mInternal(internal)
	{
	}
	
	inline ApiLayer::operator const XrApiLayerProperties &() const
	{
		return mInternal;
	}
	
	inline constexpr std::string_view ApiLayer::GetName() const
	{
		return mInternal.layerName;
	}
	
	inline constexpr Version ApiLayer::GetSpecificationVersion() const
	{
		return mInternal.specVersion;
	}
	
	inline constexpr uint32_t ApiLayer::GetLayerVersion() const
	{
		return mInternal.layerVersion;
	}
	
	inline constexpr std::string_view ApiLayer::GetDescription() const
	{
		return mInternal.description;
	}
	
	inline std::vector<Extension> ApiLayer::GetExtensions(Result &result) const
	{
		return GetApiLayerExtensions(std::string(GetName()), result);
	}
	
	inline std::vector<Extension> ApiLayer::GetExtensions() const
	{
		return GetApiLayerExtensions(std::string(GetName()));
	}
}

#endif
