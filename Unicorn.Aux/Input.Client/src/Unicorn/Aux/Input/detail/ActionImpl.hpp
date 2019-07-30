#ifndef Unicorn_Aux_Input_detail_ActionImpl_hpp
#define Unicorn_Aux_Input_detail_ActionImpl_hpp

#include "../ActionSet.hpp"
#include "../Action.hpp"

namespace Unicorn::Aux::Input::detail
{
	class ActionImpl
	{
		public:
			const ActionSet ActionSet;
			const Utils::Text::utf8 Id;
			const std::type_index Type;
			const ActionInfo Info;

			ActionImpl(class ActionSet actionSet, Utils::Text::utf8 id, std::type_index type, ActionInfo info);
	};

	inline ActionImpl::ActionImpl
	(
		class ActionSet actionSet, Utils::Text::utf8 id, std::type_index type, ActionInfo info
	) :
		ActionSet(actionSet),
		Id(std::move(id)),
		Type(type),
		Info(std::move(info))
	{
	}
}

#endif
