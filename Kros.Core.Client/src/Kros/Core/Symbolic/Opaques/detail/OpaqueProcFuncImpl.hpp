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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp

#include <Kros/Core/Symbolic/Object.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core::detail
{
	template <typename T> class OpaqueClassAdaptorImpl;
	template <typename T> class Derived;

	class OpaqueProcFuncImpl :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<OpaqueProcFuncImpl>;
		friend detail::Derived<OpaqueProcFuncImpl>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			OpaqueProcFuncImpl(std::function<Object(const Object&)> implementation);

			bool GetIsThisRuntimeProvided() const;
			Object ApplyAndInvoke(const Object& argument);
		private:
			std::function<Object(const Object&)> mImplementation;

			OpaqueProcFuncImpl(OpaqueAccess access);
	};
}

#endif
