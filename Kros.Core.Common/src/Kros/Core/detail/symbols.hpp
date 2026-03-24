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

#ifndef Kros_Core_Symbolic_detail_symbols_hpp
#define Kros_Core_Symbolic_detail_symbols_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"

namespace Kros::Core
{
	class FiatConceptClass;
	class FiatDataClass;
}

namespace Kros::Core::detail
{
	namespace symbols
	{
		namespace Domain { Symbol symbol(); }
		namespace System { Symbol symbol(); }
		namespace Session { Symbol symbol(); }

		// Misc

		namespace Id
		{
			Symbol symbol();
			FiatDataClass value();

			namespace Uuid { Symbol symbol(); }
			namespace ReverseDomainName { Symbol symbol(); }
		}

		namespace ReleaseStage
		{
			Symbol symbol();
			FiatDataClass value();

			namespace Alpha { Symbol symbol(); }
			namespace Beta { Symbol symbol(); }
			namespace ReleaseCandidate { Symbol symbol(); }
			namespace Release { Symbol symbol(); }
		}

		namespace Version
		{
			Symbol symbol();
			FiatDataClass value();
		}

		// Applications

		namespace Application
		{
			Symbol symbol();
		}

		namespace AppInstance
		{
			Symbol symbol();

			namespace Domain { Symbol symbol(); }
		}

		// Contexts

		namespace Context
		{
			Symbol symbol();

			namespace AppInstance { Symbol symbol(); }
			namespace Domain { Symbol symbol(); }
		}

		namespace DelegatedEvaluation
		{
			Symbol symbol();

			namespace Expression { Symbol symbol(); }
		}

		// Runtimes

		namespace Runtime
		{
			Symbol symbol();

			namespace AppInstance { Symbol symbol(); }
		}

		namespace RuntimeSetup
		{
			Symbol symbol();
			FiatConceptClass value();
		}

		namespace ManagedModuleReference
		{
			Symbol symbol();
			FiatDataClass value();
		}

		namespace ManagedModuleVariant
		{
			Symbol symbol();
			FiatDataClass value();
		}

		namespace LowLevel
		{
			Symbol symbol();

			namespace Abi
			{
				Symbol symbol();
				FiatDataClass value();

				namespace HyphenatedTuple { Symbol symbol(); }
			}
		}

		namespace Native
		{
			Symbol symbol();

			namespace GnuLinux
			{
				Symbol symbol();

				namespace RuntimeSetup
				{
					Symbol symbol();
					FiatDataClass value();
				}
			}
		}

		// Tasks

		namespace Intent
		{
			Symbol symbol();
			FiatDataClass value();

			namespace Class		{ Symbol symbol(); }
			namespace Arguments	{ Symbol symbol(); }
		}

		namespace IntentClassInfo
		{
			Symbol symbol();
			FiatDataClass value();

			namespace DirectIntentBase	{ Symbol symbol(); }
		}

		namespace IntentClass
		{
			Symbol symbol();
			FiatDataClass value();

			namespace Name	{ Symbol symbol(); }
			namespace Info	{ Symbol symbol(); }
		}

		namespace IntentType
		{
			Symbol symbol();
			FiatDataClass value();

			namespace Class	{ Symbol symbol(); }
		}

		namespace ActivityIntent
		{
			Symbol symbol();

			namespace Resource	{ Symbol symbol(); }
		}

		namespace ServiceIntent		{ Symbol symbol(); }

		namespace Task				{ Symbol symbol(); }
		namespace Activity			{ Symbol symbol(); }
		namespace Service			{ Symbol symbol(); }

		namespace TaskClass
		{
			Symbol symbol();

			namespace IntentType	{ Symbol symbol(); }
		}

		namespace Intents
		{
			Symbol symbol();

			// Activity
			namespace Open { Symbol symbol(); }
			namespace View { Symbol symbol(); }
			namespace Edit { Symbol symbol(); }
			namespace Play { Symbol symbol(); }

			// Service
			namespace detail::ActivateSystem { Symbol symbol(); }
			namespace detail::ActivateSession { Symbol symbol(); }
		}
	}
}

#endif
