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
			operator Intent() const;

			const ActivityIntentClass& GetClass() const;
			const ResourceIdentifier& GetResource() const;
			const Struct& GetOptionArguments() const;
		private:
			ActivityIntentClass mClass;
			ResourceIdentifier mResource;
			Struct mOptionArguments;
	};
};

#endif
