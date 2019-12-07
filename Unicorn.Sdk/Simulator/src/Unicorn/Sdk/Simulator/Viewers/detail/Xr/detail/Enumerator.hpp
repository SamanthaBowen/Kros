#ifndef Xr_detail_Enumerator_hpp
#define Xr_detail_Enumerator_hpp

#include <vector>
#include "../Result.hpp"

namespace Xr::detail
{
	template <typename T, typename Internal, auto XrEnumerate, typename... ContainerArgs>
	std::vector<T> Enumerate(Result &result, ContainerArgs &&... containerArgs)
	{
		uint32_t count;
		Result result0 = XrEnumerate(containerArgs..., 0, &count, nullptr);
		
		if (!result0.GetIsSuccess())
		{
			result = result0;
			return std::vector<T>();
		}
		
		std::vector<Internal> items(count);
		Result result1 = XrEnumerate(containerArgs..., items.size(), &count, items.data());
		
		if (!result1.GetIsSuccess())
		{
			result = result1;
			return std::vector<T>();
		}
		
		result = result1;
		return std::vector<T>(items.begin(), items.end());
	}
	
	template <typename T, typename Internal, auto XrEnumerate, XrStructureType type, typename... ContainerArgs>
	std::vector<T> EnumerateStructs(Result &result, ContainerArgs &&... containerArgs)
	{
		uint32_t count;
		Result result0 = XrEnumerate(containerArgs..., 0, &count, nullptr);
		
		if (!result0.GetIsSuccess())
		{
			result = result0;
			return std::vector<T>();
		}
		
		std::vector<Internal> items(count, { type });
		Result result1 = XrEnumerate(containerArgs..., items.size(), &count, items.data());
		
		if (!result1.GetIsSuccess())
		{
			result = result1;
			return std::vector<T>();
		}
		
		result = result1;
		return std::vector<T>(items.begin(), items.end());
	}
}

#endif
