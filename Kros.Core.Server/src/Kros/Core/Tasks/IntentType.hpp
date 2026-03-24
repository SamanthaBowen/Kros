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

#ifndef Kros_Core_Tasks_IntentType_hpp
#define Kros_Core_Tasks_IntentType_hpp

#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

#include "IntentClass.hpp"

namespace Kros::Core
{
	struct ActivityIntentType;
	struct ServiceIntentType;

	struct IntentType
	{
		IntentClass Class;

		explicit operator ActivityIntentType() const;
		explicit operator ServiceIntentType() const;
	};

	struct ActivityIntentType
	{
		ActivityIntentClass Class;

		inline operator IntentType() const
		{
			return IntentType { Class };
		}
	};

	struct ServiceIntentType
	{
		ServiceIntentClass Class;

		inline operator IntentType() const
		{
			return IntentType { Class };
		}
	};

	inline IntentType::operator ActivityIntentType() const
	{
		return ActivityIntentType { ActivityIntentClass(Class) };
	}

	inline IntentType::operator ServiceIntentType() const
	{
		return ServiceIntentType { ServiceIntentClass(Class) };
	}
	
	template <>
	struct SymbolicTraits<IntentType> :
		GeneratedDataClassSymbolicTraits
		<
			IntentType,
			SymbolicTypeExportTraits<detail::symbols::IntentType::symbol>,
			SymbolicTypeImportTraits<detail::symbols::IntentType::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::IntentType::Class::symbol, &IntentType::Class>
		>
	{
	};
};

#endif
