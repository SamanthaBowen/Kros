#ifndef Kros_Core_Tasks_ActivityIntent_hpp
#define Kros_Core_Tasks_ActivityIntent_hpp

#include <Kros/Core/Resources/ResourceIdentifier.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>

#include "Intent.hpp"

namespace Kros::Core
{
	class ActivityIntent
	{
		public:
			static ActivityIntentClass GetBaseClass();

			operator Intent() const;

			const ActivityIntentClass& GetClass() const;
			const ResourceIdentifier& GetResource() const;
			const Struct& GetOptionArguments() const;
		private:
			ActivityIntentClass mClass;
			ResourceIdentifier mResource;
			Struct mOptionArguments;
	};

	inline const ActivityIntentClass& ActivityIntent::GetClass() const
	{
		return mClass;
	}

	inline const ResourceIdentifier& ActivityIntent::GetResource() const
	{
		return mResource;
	}

	inline const Struct& ActivityIntent::GetOptionArguments() const
	{
		return mOptionArguments;
	}
};

#endif
