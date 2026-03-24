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

#ifndef Kros_Core_Domain_hpp
#define Kros_Core_Domain_hpp

#include <memory>
#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	namespace detail
	{
		template <typename T> class OpaqueClassAdaptorImpl;
		template <typename T> class Derived;
	}

	class Domain :
		public virtual Opaque
	{
		friend detail::OpaqueClassAdaptorImpl<Domain>;
		friend detail::Derived<Domain>;

		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			static std::shared_ptr<Domain> GetCurrent();

			std::shared_ptr<Domain> GetParent();

			[[nodiscard]] std::shared_ptr<const InterfaceDefinition> TryGetInterfaceDefinition(const Interface& interface) const;
			// TODO: [[nodiscard]] cupl::registration<Interface> RegisterInterfaceDefinition(InterfaceDefinition interfaceDefinition);

			// TODO: [[nodiscard]] std::optional<ManagedModuleEntry> TryGetModuleEntry(ManagedModuleReference ref) const;
			// TODO: [[nodiscard]] cupl::registration<ManagedModuleId> RegisterModuleEntry(ManagedModuleEntry moduleEntry);

			// TODO: [[nodiscard]] const ContentProvider& GetGeneralContentProvider() const;
			// TODO: [[nodiscard]] cupl::registration<std::shared_ptr<ContentProvider>> RegisterContentProvider(std::shared_ptr<ContentProvider> contentProvider);
		private:
			Domain(OpaqueAccess access);
	};

	namespace ThisDomain
	{
		[[nodiscard]] std::shared_ptr<const InterfaceDefinition> TryGetInterfaceDefinition(const Interface& interface);
	}
}

#endif
