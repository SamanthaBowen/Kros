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

#ifndef Kros_Core_Runtimes_RuntimeFactoryInputType_hpp
#define Kros_Core_Runtimes_RuntimeFactoryInputType_hpp

#include <unordered_set>

#include <Kros/Core/Symbolic/Class.hpp>

namespace Kros::Core
{
	class RuntimeSetup;

	class RuntimeFactoryInputType
	{
		public:
			RuntimeFactoryInputType(Class element);
			RuntimeFactoryInputType(std::unordered_set<Class> items);

			bool Contains(const RuntimeSetup& obj) const;
		private:
			std::unordered_set<Class> mItems;
	};

	inline RuntimeFactoryInputType::RuntimeFactoryInputType(Class element) :
		RuntimeFactoryInputType(std::unordered_set<Class> { element })
	{
	}
}

#include <Kros/Core/Runtimes/RuntimeSetup.hpp>

namespace Kros::Core
{
	inline RuntimeFactoryInputType::RuntimeFactoryInputType(std::unordered_set<Class> items) :
		mItems(std::move(items))
	{
		const auto& runtimeSetupType = RuntimeSetup::symbolic_type();

		for (const auto& item : mItems)
		{
			if (!item.SubtypeOf(runtimeSetupType))
				throw std::invalid_argument("Runtime Factory Input Type must be a union of Runtime Setup subclasses.");
		}
	}

	inline bool RuntimeFactoryInputType::Contains(const RuntimeSetup& obj) const
	{
		auto object = Object(obj);

		for (const auto& item : mItems)
		{
			if (object.Is(item))
				return true;
		}

		return false;
	}
}

#endif
