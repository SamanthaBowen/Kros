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

#ifndef Kros_Core_Tasks_Intent_hpp
#define Kros_Core_Tasks_Intent_hpp

#include <Kros/Core/Symbolic/DataClass.hpp>
#include <Kros/Core/Symbolic/Struct.hpp>
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

#include "Kros/Core/detail/symbols.hpp"

#include "IntentClass.hpp"

namespace Kros::Core
{
	struct IntentType;

	class Intent
	{
		public:
			Intent(IntentClass class_, Struct arguments);

			const IntentClass& GetClass() const;
			const Struct& GetArguments() const;

			bool Is(const IntentType& type) const;
		private:
			IntentClass mClass;
			Struct mArguments;
	};

	inline const IntentClass& Intent::GetClass() const
	{
		return mClass;
	}

	inline const Struct& Intent::GetArguments() const
	{
		return mArguments;
	}

	template <>
	struct SymbolicTraits<Intent> :
		GeneratedDataClassSymbolicTraits
		<
			Intent,
			SymbolicTypeExportTraits<detail::symbols::Intent::symbol>,
			SymbolicTypeImportTraits<detail::symbols::Intent::value>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Intent::Class::symbol, &Intent::GetClass>,
			SymbolicCanonicalStructFieldTraits<&detail::symbols::Intent::Arguments::symbol, &Intent::GetArguments>
		>
	{
	};
};

#endif
