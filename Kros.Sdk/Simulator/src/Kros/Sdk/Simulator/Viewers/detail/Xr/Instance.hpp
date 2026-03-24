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

#ifndef Xr_Instance_hpp
#define Xr_Instance_hpp

#include <optional>
#include <openxr/openxr.h>

#include "Event.hpp"
#include "InstanceCreateInfo.hpp"
#include "InstanceProperties.hpp"
#include "Path.hpp"
#include "Result.hpp"
#include "Session.hpp"
#include "System.hpp"
#include "SystemRequest.hpp"

namespace Xr
{
	class Instance
	{
		public:
			Instance(const Instance &) = delete;

			constexpr Instance();
			Instance(Instance &&other);
			constexpr Instance(std::nullptr_t np);
			constexpr explicit Instance(XrInstance internal);

			Instance(const InstanceCreateInfo &createInfo);
			Instance(const InstanceCreateInfo &createInfo, Result &result);

			~Instance();

			constexpr operator XrInstance();

			Instance &operator =(Instance &&rhs);

			template <typename FunctionPointer>
			FunctionPointer GetProcedure(const char *name, Result &result);

			template <typename FunctionPointer>
			FunctionPointer GetProcedure(const char *name);

			InstanceProperties GetProperties();
			InstanceProperties GetProperties(Result &result);

			SystemId GetSystemId(const SystemRequest &request);
			SystemId GetSystemId(const SystemRequest &request, Result &result);
			SystemId GetSystemId(FormFactor formFactor);
			System GetSystem(SystemId id);
			System GetSystem(const SystemRequest &request);
			System GetSystem(const SystemRequest &request, Result &result);
			System GetSystem(FormFactor formFactor);
			
			Session CreateSession(const SessionCreateInfo &createInfo);
			Session CreateSession(const SessionCreateInfo &createInfo, Result &result);
			Session CreateSession(SystemId systemId);
			
			std::optional<Event> PollEvent(Result &result);
			std::optional<Event> PollEvent();
			
			Path GetPath(const std::string &str, Result &result);
			Path GetPath(const std::string &str);
			std::string GetString(Path path, Result &result);
			std::string GetString(Path path);
		private:
			XrInstance mInternal;
	};
	
	inline constexpr Instance::Instance() :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline Instance::Instance(Instance &&other) :
		mInternal(std::exchange(other.mInternal, XR_NULL_HANDLE))
	{
	}
	
	inline constexpr Instance::Instance(std::nullptr_t np) :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline constexpr Instance::Instance(XrInstance internal) :
		mInternal(internal)
	{
	}
	
	inline Instance::Instance(const InstanceCreateInfo &createInfo)
	{
		Result result = xrCreateInstance(&(const XrInstanceCreateInfo &)createInfo, &mInternal);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline Instance::Instance(const InstanceCreateInfo &createInfo, Result &result)
	{
		result = xrCreateInstance(&(const XrInstanceCreateInfo &)createInfo, &mInternal);
	}
	
	inline Instance::~Instance()
	{
		if (mInternal)
			xrDestroyInstance(mInternal);
	}
	
	inline constexpr Instance::operator XrInstance()
	{
		return mInternal;
	}
	
	inline Instance &Instance::operator =(Instance &&rhs)
	{
		std::swap(mInternal, rhs.mInternal);
		return *this;
	}
	
	template <typename FunctionPointer>
	FunctionPointer Instance::GetProcedure(const char *name, Result &result)
	{
		PFN_xrVoidFunction function;

		result = xrGetInstanceProcAddr(*this, name, &function);
		return FunctionPointer(function);
	}

	template <typename FunctionPointer>
	FunctionPointer Instance::GetProcedure(const char *name)
	{
		Result result;
		auto function = GetProcedure<FunctionPointer>(name, result);

		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));

		return function;
	}
	
	inline InstanceProperties Instance::GetProperties(Result &result)
	{
		InstanceProperties properties;
		
		result = xrGetInstanceProperties(mInternal, &(XrInstanceProperties &)(properties));
		return properties;
	}
	
	inline InstanceProperties Instance::GetProperties()
	{
		Result result;
		InstanceProperties properties = GetProperties(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return properties;
	}
	
	inline SystemId Instance::GetSystemId(const SystemRequest &request, Result &result)
	{
		XrSystemId systemId;
		result = xrGetSystem(mInternal, &(const XrSystemGetInfo &)request, &systemId);
		
		return systemId;
	}
	
	inline SystemId Instance::GetSystemId(const SystemRequest &request)
	{
		Result result;
		SystemId systemId = GetSystemId(request, result);
		
		if (result != XR_SUCCESS)
			throw std::system_error(make_error_code(result));
		
		return systemId;
	}
	
	inline SystemId Instance::GetSystemId(FormFactor formFactor)
	{
		return GetSystemId(SystemRequest(formFactor));
	}
	
	inline System Instance::GetSystem(SystemId id)
	{
		return System(*this, id);
	}
	
	inline System Instance::GetSystem(const SystemRequest &request, Result &result)
	{
		return GetSystem(GetSystemId(request, result));
	}
	
	inline System Instance::GetSystem(const SystemRequest &request)
	{
		return GetSystem(GetSystemId(request));
	}
	
	inline System Instance::GetSystem(FormFactor formFactor)
	{
		return GetSystem(GetSystemId(formFactor));
	}
	
	inline Session Instance::CreateSession(const SessionCreateInfo &createInfo)
	{
		Result result;
		Session session = CreateSession(createInfo, result);
		
		if (result != XR_SUCCESS)
			throw std::system_error(make_error_code(result));
		
		return session;
	}
	
	inline Session Instance::CreateSession(const SessionCreateInfo &createInfo, Result &result)
	{
		return Session(*this, createInfo, result);
	}
	
	inline Session Instance::CreateSession(SystemId systemId)
	{
		return CreateSession(SessionCreateInfo(systemId));
	}
	
	inline std::optional<Event> Instance::PollEvent(Result &result)
	{
		std::optional<Event> event = std::make_optional<Event>();
		
		Result r = xrPollEvent(mInternal, &(event->GetInternal()));
		
		result = r;
		
		if (r == XR_SUCCESS)
			return event;
		else
			return std::nullopt;
	}
	
	inline std::optional<Event> Instance::PollEvent()
	{
		Result result;
		auto event = PollEvent(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return event;
	}
	
	inline Path Instance::GetPath(const std::string &str, Result &result)
	{
		XrPath path;
		
		result = xrStringToPath(mInternal, str.c_str(), &path);
		return path;
	}
	
	inline Path Instance::GetPath(const std::string &str)
	{
		Result result;
		Path path = GetPath(str, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return path;
	}

	inline std::string Instance::GetString(Path path, Result &result)
	{
		uint32_t strBufferSize;

		result = xrPathToString(mInternal, path, 0, &strBufferSize, nullptr);

		if (!result.GetIsSuccess())
			return "";

		std::string str;
		str.resize(strBufferSize - 1);

		result = xrPathToString(mInternal, path, str.size() + 1, &strBufferSize, str.data());

		return str;
	}

	inline std::string Instance::GetString(Path path)
	{
		Result result;
		auto str = GetString(path, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return str;
	}
}

#endif
