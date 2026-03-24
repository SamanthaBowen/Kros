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

#ifndef Xr_InstanceCreateInfo_hpp
#define Xr_InstanceCreateInfo_hpp

#include <algorithm>
#include <string_view>

#include <openxr/openxr.h>

#include "Version.hpp"

namespace Xr
{
	class InstanceCreateInfo
	{
		public:
			InstanceCreateInfo();
			~InstanceCreateInfo();
			
			constexpr operator const XrInstanceCreateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			std::string_view GetApplicationName() const;
			void SetApplicationName(std::string_view name);
			uint32_t GetApplicationVersion() const;
			void SetApplicationVersion(uint32_t version);
			
			std::string_view GetEngineName() const;
			void SetEngineName(std::string_view name);
			uint32_t GetEngineVersion() const;
			void SetEngineVersion(uint32_t version);
			
			Version GetApiVersion() const;
			void SetApiVersion(Version version);
			void SetApiVersion(uint16_t major, uint16_t minor, uint32_t patch);
			
			void AddEnabledApiLayer(std::string_view apiLayer);
			void AddEnabledExtension(std::string_view extension);
			
			template <typename Itr>
			void AddEnabledExtensions(Itr &&extensionsBegin, Itr &&extensionsEnd);
		private:
			XrInstanceCreateInfo mInternal;
			std::vector<const char *> mEnabledApiLayers;
			std::vector<const char *> mEnabledExtensions;
	};
	
	inline InstanceCreateInfo::InstanceCreateInfo() :
		mInternal({ XR_TYPE_INSTANCE_CREATE_INFO })
	{
		SetNext(nullptr);
		mInternal.createFlags = 0;
		
		SetApplicationName("");
		SetApplicationVersion(1);
		SetEngineName("");
		SetEngineVersion(0);
		SetApiVersion(Version::OpenxrCurrentApiVersion);
		
		mInternal.enabledApiLayerCount = 0;
		mInternal.enabledApiLayerNames = nullptr;
		mInternal.enabledExtensionCount = 0;
		mInternal.enabledExtensionNames = nullptr;
	}
	
	inline InstanceCreateInfo::~InstanceCreateInfo()
	{
		for (auto str : mEnabledApiLayers)
			delete [] str;
		
		for (auto str : mEnabledExtensions)
			delete [] str;
	}
	
	inline constexpr InstanceCreateInfo::operator const XrInstanceCreateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *InstanceCreateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void InstanceCreateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline std::string_view InstanceCreateInfo::GetApplicationName() const
	{
		return mInternal.applicationInfo.applicationName;
	}
	
	inline void InstanceCreateInfo::SetApplicationName(std::string_view name)
	{
		if (XR_MAX_APPLICATION_NAME_SIZE < name.size() + 1)
			throw std::logic_error("name too long.");
		
		std::copy_n(name.data(), name.size(), mInternal.applicationInfo.applicationName);
		mInternal.applicationInfo.applicationName[name.size()] = '\0';
	}
	
	inline uint32_t InstanceCreateInfo::GetApplicationVersion() const
	{
		return mInternal.applicationInfo.applicationVersion;
	}
	
	inline void InstanceCreateInfo::SetApplicationVersion(uint32_t version)
	{
		mInternal.applicationInfo.applicationVersion = version;
	}
	
	inline std::string_view InstanceCreateInfo::GetEngineName() const
	{
		return mInternal.applicationInfo.engineName;
	}
	
	inline void InstanceCreateInfo::SetEngineName(std::string_view name)
	{
		if (XR_MAX_ENGINE_NAME_SIZE < name.size() + 1)
			throw std::logic_error("name too long.");
		
		std::copy_n(name.data(), name.size(), mInternal.applicationInfo.engineName);
		mInternal.applicationInfo.engineName[name.size()] = '\0';
	}
	
	inline uint32_t InstanceCreateInfo::GetEngineVersion() const
	{
		return mInternal.applicationInfo.engineVersion;
	}
	
	inline void InstanceCreateInfo::SetEngineVersion(uint32_t version)
	{
		mInternal.applicationInfo.engineVersion = version;
	}
	
	inline Version InstanceCreateInfo::GetApiVersion() const
	{
		return mInternal.applicationInfo.apiVersion;
	}
	
	inline void InstanceCreateInfo::SetApiVersion(Version version)
	{
		mInternal.applicationInfo.apiVersion = version;
	}
	
	inline void InstanceCreateInfo::SetApiVersion(uint16_t major, uint16_t minor, uint32_t patch)
	{
		SetApiVersion({ major, minor, patch });
	}
	
	inline void InstanceCreateInfo::AddEnabledApiLayer(std::string_view apiLayer)
	{
		char *str = new char[apiLayer.size() + 1];
		std::copy_n(apiLayer.data(), apiLayer.size(), str);
		str[apiLayer.size()] = '\0';
		
		mEnabledApiLayers.push_back(str);
		mInternal.enabledApiLayerCount = mEnabledApiLayers.size();
		mInternal.enabledApiLayerNames = mEnabledApiLayers.data();
	}
	
	inline void InstanceCreateInfo::AddEnabledExtension(std::string_view extension)
	{
		char *str = new char[extension.size() + 1];
		std::copy_n(extension.data(), extension.size(), str);
		str[extension.size()] = '\0';
		
		mEnabledExtensions.push_back(str);
		mInternal.enabledExtensionCount = mEnabledExtensions.size();
		mInternal.enabledExtensionNames = mEnabledExtensions.data();
	}
	
	template <typename Itr>
	inline void InstanceCreateInfo::AddEnabledExtensions(Itr &&extensionsBegin, Itr &&extensionsEnd)
	{
		for (Itr itr = extensionsBegin; itr != extensionsEnd; ++itr)
			AddEnabledExtension(*itr);
	}
}

#endif
