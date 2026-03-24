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

#ifndef Xr_ViewConfiguration_hpp
#define Xr_ViewConfiguration_hpp

#include <vector>
#include <openxr/openxr.h>

#include "Result.hpp"
#include "ViewConfigurationType.hpp"
#include "ViewConfigurationProperties.hpp"
#include "ViewConfigurationView.hpp"
#include "EnvironmentBlendMode.hpp"

namespace Xr
{
	class System;
	
	class ViewConfiguration
	{
		friend System;
		
		public:
			constexpr ViewConfigurationType GetType() const;
			ViewConfigurationProperties GetProperties(Result &result);
			ViewConfigurationProperties GetProperties();
			std::vector<ViewConfigurationView> GetViews(Result &result);
			std::vector<ViewConfigurationView> GetViews();
			
			std::vector<EnvironmentBlendMode> GetEnvironmentBlendModes(Result &result);
			std::vector<EnvironmentBlendMode> GetEnvironmentBlendModes();
		private:
			System mSystem;
			ViewConfigurationType mType;
			
			constexpr ViewConfiguration(System system, ViewConfigurationType type);
	};
}

#include "System.hpp"

namespace Xr
{
	inline constexpr ViewConfiguration::ViewConfiguration(System system, ViewConfigurationType type) :
		mSystem(system),
		mType(type)
	{
	}
	
	inline constexpr ViewConfigurationType ViewConfiguration::GetType() const
	{
		return mType;
	}
	
	inline ViewConfigurationProperties ViewConfiguration::GetProperties(Result &result)
	{
		ViewConfigurationProperties properties;
		result = xrGetViewConfigurationProperties(mSystem.GetInstance(), mSystem.GetId(), mType, &(XrViewConfigurationProperties &)properties);
		
		return properties;
	}
	
	inline ViewConfigurationProperties ViewConfiguration::GetProperties()
	{
		Result result;
		auto properties = GetProperties(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return properties;
	}
	
	inline std::vector<ViewConfigurationView> ViewConfiguration::GetViews(Result &result)
	{
		return detail::Enumerate<ViewConfigurationView, XrViewConfigurationView, xrEnumerateViewConfigurationViews>(result, mSystem.GetInstance(), mSystem.GetId(), mType);
	}
	
	inline std::vector<ViewConfigurationView> ViewConfiguration::GetViews()
	{
		Result result;
		auto views = GetViews(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return views;
	}
	
	inline std::vector<EnvironmentBlendMode> ViewConfiguration::GetEnvironmentBlendModes(Result &result)
	{
		return detail::Enumerate<EnvironmentBlendMode, XrEnvironmentBlendMode, xrEnumerateEnvironmentBlendModes>(result, mSystem.GetInstance(), mSystem.GetId(), mType);
	}
	
	inline std::vector<EnvironmentBlendMode> ViewConfiguration::GetEnvironmentBlendModes()
	{
		Result result;
		auto environmentBlendMode = GetEnvironmentBlendModes(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return environmentBlendMode;
	}
}

#endif
