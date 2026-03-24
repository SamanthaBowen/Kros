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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncImpl_hpp

#include <Kros/Core/Symbolic/Object.hpp>
#include <Kros/Core/Symbolic/Opaques/ConstructorInfo.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp"

namespace Kros::Core::detail
{
	class OpaqueConcreteConstructor;
	template <typename T> class OpaqueClassAdaptorImpl;
	template <typename T> class Derived;

	class OpaqueConstructorFuncImpl :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<OpaqueConstructorFuncImpl>;
		friend detail::Derived<OpaqueConstructorFuncImpl>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			OpaqueClass GetConstructedClass() const;
			ConstructorInfo GetInfo() const;

			OpaqueAccess CreateInstance(Object argument) const;
		private:
			mutable std::optional<OpaqueClass> mConstructedClassCached;
			mutable std::optional<ConstructorInfo> mInfoCached;

			OpaqueConstructorFuncImpl(OpaqueAccess access);
	};
}

#endif
