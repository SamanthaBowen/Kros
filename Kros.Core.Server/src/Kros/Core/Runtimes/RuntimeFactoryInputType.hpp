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
