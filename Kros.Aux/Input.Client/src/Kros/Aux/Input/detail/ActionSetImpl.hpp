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

#ifndef Kros_Aux_Input_detail_ActionSetImpl_hpp
#define Kros_Aux_Input_detail_ActionSetImpl_hpp

#include <memory>
#include <unordered_map>

#include "../ActionSet.hpp"
#include "../Action.hpp"

namespace Kros::Aux::Input::detail
{
	class ActionSetImpl
	{
		friend ActionSet;

		public:
			const Core::Id Id;
			const ActionSetInfo Info;

			ActionSetImpl(Core::Id id, ActionSetInfo info);
			~ActionSetImpl();
		private:
			std::unordered_map<Utils::Text::utf8, std::unique_ptr<detail::ActionImpl>> mActions;

			Action<void> GetActionImpl(Utils::Text::utf8_view id) const;
			Action<void> ExportActionImpl(Utils::Text::utf8 id, std::type_index type, ActionInfo &&info);
	};
}

#endif
