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
