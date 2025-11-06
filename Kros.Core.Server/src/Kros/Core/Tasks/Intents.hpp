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
