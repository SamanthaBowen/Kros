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

#ifndef Kros_Core_Tasks_Intents_hpp
#define Kros_Core_Tasks_Intents_hpp

#include <Kros/Core/Symbolic/DataClass.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

#include "IntentClass.hpp"
#include "ServiceIntent.hpp"

namespace Kros::Core::Intents
{
	struct Classes;

	const Classes& GetClasses();

	struct Classes
	{
		friend const Classes& Intents::GetClasses();

		public:
			// Activity
			ActivityIntentClass Activity;	//!< Base class of all Activity Intents.
			ActivityIntentClass Open;		//!< Open a resource.
			ActivityIntentClass View;		//!< View a resource without intending to edit.
			ActivityIntentClass Edit;		//!< Edit a resource.
			ActivityIntentClass Play;		//!< Play an interative experience resource (like a game).

			// Service
			ServiceIntentClass Service;	//!< Base class of all Activity Intents.
			// TODO: ServiceIntentClass Host;	//!< Host a resource at another resource address.

			// TODO: Generalize or Refactor
			ServiceIntentClass ActivateSystem;	//!< Activate the local System.
			ServiceIntentClass ActivateSession;	//!< Activate a local Session.
		private:
			Classes();
	};

	class ActivateSystemIntent
	{
		public:
			ActivateSystemIntent();
			ActivateSystemIntent(Struct arguments);

			operator ServiceIntent() const;

			const ServiceIntentClass& GetClass() const;
			const Struct& GetArguments() const;
		private:
			Struct mArguments;
	};

	class ActivateSessionIntent
	{
		public:
			ActivateSessionIntent();
			ActivateSessionIntent(Struct arguments);

			operator ServiceIntent() const;

			const ServiceIntentClass& GetClass() const;
			const Struct& GetArguments() const;
		private:
			Struct mArguments;
	};

	inline ActivateSystemIntent::operator ServiceIntent() const
	{
		return ServiceIntent(Intents::GetClasses().ActivateSystem, mArguments);
	}

	inline ActivateSessionIntent::operator ServiceIntent() const
	{
		return ServiceIntent(Intents::GetClasses().ActivateSession, mArguments);
	}
};

#endif
