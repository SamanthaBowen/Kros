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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueClassImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueClassImpl_hpp

#include <memory>
#include <unordered_set>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	class OpaqueClass;
	struct OpauqeClassInfo;
}

namespace Kros::Core::detail
{
	template <typename T> class OpaqueClassAdaptorImpl;
	template <typename T> class Derived;

	class OpaqueClassImpl :
		public virtual Opaque
	{
		friend OpaqueClass;
		friend detail::OpaqueClassAdaptorImpl<OpaqueClassImpl>;
		friend detail::Derived<OpaqueClassImpl>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			// TODO: OpaqueClassImpl(/* TODO: OpaqueClassInfo */);

			const OpaqueClassInfo& GetInfo() const;
			const std::set<const OpaqueClassImpl*>& GetIndirectOpaqueBases() const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const OpaqueClassImpl* type) const;
		private:
			static std::shared_ptr<OpaqueClassImpl> GenerateOpaqueClassOpaqueClassImpl();

			mutable std::optional<OpaqueClassInfo> mInfoCached;
			mutable std::optional<std::set<const OpaqueClassImpl*>> mIndirectOpaqueBasesCached;

			OpaqueClassImpl(OpaqueAccess access);
	};
}

#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"

#endif
