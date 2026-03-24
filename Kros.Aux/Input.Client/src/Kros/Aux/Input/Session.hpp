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

#ifndef Kros_Aux_Input_Session_hpp
#define Kros_Aux_Input_Session_hpp

#include <memory>
#include <unordered_map>

#include "ActionSet.hpp"
#include "Component.hpp"

namespace Kros::Aux::Input
{
	//! \brief Represents a user input session that hosts Actions and Components.
	class Session
	{
		public:
			//! \brief Get singleton instance.
			static Session &GetInstance();

			//! \brief Get ActionSet by ID.
			ActionSet GetActionSet(const Core::Id &id) const;

			//! \brief Create and export ActionSet with given ID and info.
			ActionSet ExportActionSet(Core::Id &&id, ActionSetInfo &&info);

			//! \brief Get Component by ID.
			template <typename T = void>
			Component<T> GetComponent(const Core::Id &id) const;

			//! \brief Create and export Component with given ID and info.
			template <typename T>
			Component<T> ExportComponent(Core::Id &&id, ComponentInfo &&info);
		private:
			std::unordered_map<Core::Id, std::unique_ptr<detail::ActionSetImpl>> mActionSets;
			std::unordered_map<Core::Id, std::unique_ptr<detail::ComponentImpl>> mComponents;

			Session();
			~Session();

			Component<void> GetComponentImpl(const Core::Id &id) const;
			Component<void> ExportComponentImpl(Core::Id &&id, std::type_index type, ComponentInfo &&info);
	};

	template <typename T>
	inline Component<T> Session::GetComponent(const Core::Id &id) const
	{
		const auto component = GetComponentImpl(id);

		if constexpr (std::is_same_v<T, void>())
			return component;
		else
		{
			if (component.GetType() != typeid(T))
				throw std::logic_error("Wrong component type.");

			return Component<T>(component);
		}
	}

	template <typename T>
	Component<T> Session::ExportComponent(Core::Id &&id, ComponentInfo &&info)
	{
		return Component<T>(ExportComponentImpl(std::move(id), typeid(T), std::move(info)));
	}
}

#endif
