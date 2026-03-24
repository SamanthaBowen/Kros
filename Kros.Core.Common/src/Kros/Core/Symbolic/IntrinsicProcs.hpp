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

#ifndef Kros_Core_Symbolic_IntrinsicProcs_hpp
#define Kros_Core_Symbolic_IntrinsicProcs_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <Kros/Core/Symbolic/Object.hpp>

namespace Kros::Core
{
	class FiatDataClass;

	struct ReturnProc
	{
		Object Result;

		explicit ReturnProc(Object result);

		bool operator ==(const ReturnProc& rhs) const;
		bool operator !=(const ReturnProc& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;

		Object Invoke() const;
	};
}

#include "Standard/Functions.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<ReturnProc> :
		GeneratedDataClassSymbolicTraits
		<
			ReturnProc,
			SymbolicTypeExportTraits<Standard::ReturnProc::symbol>,
			SymbolicTypeImportTraits<Standard::ReturnProc::value>,
			SymbolicCanonicalFieldTraits<Standard::ReturnProc::Result::symbol, &ReturnProc::Result>
		>
	{
	};

	inline ReturnProc::ReturnProc(Object result) :
		Result(std::move(result))
	{
	}

	inline bool ReturnProc::operator ==(const ReturnProc& rhs) const
	{
		return (Result == rhs.Result);
	}

	inline bool ReturnProc::operator !=(const ReturnProc& rhs) const
	{
		return *this != rhs;
	}

	inline size_t ReturnProc::hash_code() const
	{
		return Utils::combined_hash(Result);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::ReturnProc>
	{
		inline size_t operator ()(const Kros::Core::ReturnProc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "FiatDataClass.hpp"

#endif
