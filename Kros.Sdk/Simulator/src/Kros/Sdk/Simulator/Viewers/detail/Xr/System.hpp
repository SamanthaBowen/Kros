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

#ifndef Xr_System_hpp
#define Xr_System_hpp

#include <vector>
#include <openxr/openxr.h>

#include "Result.hpp"
#include "ViewConfigurationType.hpp"
#include "detail/Enumerator.hpp"

namespace Xr
{
	class Instance;
	class ViewConfiguration;
	
	class SystemId
	{
		public:
			constexpr SystemId(std::nullptr_t np);
			constexpr SystemId(XrSystemId internal);
			
			constexpr operator XrSystemId() const;
			
			constexpr bool operator ==(SystemId rhs) const;
			constexpr bool operator !=(SystemId rhs) const;
		private:
			XrSystemId mInternal;
	};
	
	inline constexpr SystemId::SystemId(std::nullptr_t np) :
		mInternal(XR_NULL_SYSTEM_ID)
	{
	}
	
	inline constexpr SystemId::SystemId(XrSystemId internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr SystemId::operator XrSystemId() const
	{
		return mInternal;
	}
	
	inline constexpr bool SystemId::operator ==(SystemId rhs) const
	{
		return mInternal == rhs.mInternal;
	}
	
	inline constexpr bool SystemId::operator !=(SystemId rhs) const
	{
		return mInternal != rhs.mInternal;
	}
	
	class System
	{
		friend Instance;
		friend ViewConfiguration;
		
		public:
			constexpr System(std::nullptr_t np);
			
			constexpr SystemId GetId() const;
			ViewConfiguration GetViewConfiguration(ViewConfigurationType type);
			std::vector<ViewConfigurationType> GetViewConfigurationTypes(Result &result);
			std::vector<ViewConfigurationType> GetViewConfigurationTypes();
		private:
			XrInstance mInstance;
			SystemId mId;
			
			constexpr System(XrInstance instance, SystemId id);
			
			constexpr XrInstance GetInstance() const;
	};
}

#include "ViewConfiguration.hpp"

namespace Xr
{
	inline constexpr System::System(std::nullptr_t np) :
		mInstance(XR_NULL_SYSTEM_ID),
		mId(np)
	{
	}
	
	inline constexpr System::System(XrInstance instance, SystemId id) :
		mInstance(instance),
		mId(id)
	{
	}
	
	inline constexpr XrInstance System::GetInstance() const
	{
		return mInstance;
	}
	
	inline constexpr SystemId System::GetId() const
	{
		return mId;
	}
	
	inline ViewConfiguration System::GetViewConfiguration(ViewConfigurationType type)
	{
		return ViewConfiguration(*this, type);
	}
	
	inline std::vector<ViewConfigurationType> System::GetViewConfigurationTypes(Result &result)
	{
		return detail::Enumerate<ViewConfigurationType, XrViewConfigurationType, xrEnumerateViewConfigurations>(result, mInstance, mId);
	}
	
	inline std::vector<ViewConfigurationType> System::GetViewConfigurationTypes()
	{
		Result result;
		auto viewConfigurations = GetViewConfigurationTypes(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return viewConfigurations;
	}
}

#endif
