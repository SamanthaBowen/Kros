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

#ifndef Kros_Core_Tasks_ActivityIntent_hpp
#define Kros_Core_Tasks_ActivityIntent_hpp

#include <Kros/Core/Resources/ResourceIdentifier.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>

#include "Intent.hpp"

namespace Kros::Core
{
	struct ActivityIntentType;

	class ActivityIntent
	{
		public:
			static ActivityIntentClass GetBaseClass();

			ActivityIntent(ActivityIntentClass class_, ResourceIdentifier resource, Struct optionArguments);

			operator Intent() const;

			const ActivityIntentClass& GetClass() const;
			const ResourceIdentifier& GetResource() const;
			const Struct& GetOptionArguments() const;

			bool Is(const ActivityIntentType& type) const;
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
