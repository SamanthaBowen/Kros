#ifndef Unicorn_Aux_Input_detail_ActionSetImpl_hpp
#define Unicorn_Aux_Input_detail_ActionSetImpl_hpp

#include <memory>
#include <unordered_map>

#include "../ActionSet.hpp"
#include "../Action.hpp"

namespace Unicorn::Aux::Input::detail
{
	class ActionSetImpl
	{
		friend ActionSet;

		public:
			const Utils::Id Id;
			const ActionSetInfo Info;

			ActionSetImpl(Utils::Id id, ActionSetInfo info);
			~ActionSetImpl();
		private:
			std::unordered_map<Utils::Text::utf8, std::unique_ptr<detail::ActionImpl>> mActions;

			Action<void> GetActionImpl(Utils::Text::utf8_view id) const;
			Action<void> ExportActionImpl(Utils::Text::utf8 id, std::type_index type, ActionInfo &&info);
	};
}

#endif
