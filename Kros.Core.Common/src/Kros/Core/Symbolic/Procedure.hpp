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

#ifndef Kros_Core_Symbolic_Procedure_hpp
#define Kros_Core_Symbolic_Procedure_hpp

#include <variant>

#include "IntrinsicProcs.hpp"
#include "Opaques/OpaqueProc.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core
{
	namespace detail
	{
		template <typename T, typename Enabled>
		struct ObjectCaster;
	}

	class Procedure
	{
		template <typename T, typename Enabled>
		friend struct detail::ObjectCaster;

		public:
			Procedure(OpaqueProc other);

			operator Object() const;
			explicit operator OpaqueProc() const;

			bool operator ==(const Procedure& rhs) const;
			bool operator !=(const Procedure& rhs) const;

			size_t hash_code() const;

			Object Invoke() const;
		private:
			using ProcedureVariant = std::variant<ReturnProc, OpaqueProc>;

			ProcedureVariant mValue;

			Procedure(ProcedureVariant value);
	};

	inline Procedure::Procedure(OpaqueProc other) :
		mValue(std::move(other))
	{
	}

	inline Procedure::operator Object() const
	{
		return std::visit([](auto o) { return (Object)o; }, mValue);
	}

	inline bool Procedure::operator ==(const Procedure& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool Procedure::operator !=(const Procedure& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t Procedure::hash_code() const
	{
		return std::hash<ProcedureVariant>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::Procedure>
	{
		inline size_t operator ()(const Kros::Core::Procedure& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
