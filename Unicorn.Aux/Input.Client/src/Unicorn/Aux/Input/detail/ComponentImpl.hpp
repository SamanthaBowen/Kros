#ifndef Unicorn_Aux_Input_detail_ComponentImpl_hpp
#define Unicorn_Aux_Input_detail_ComponentImpl_hpp

#include "../ComponentInfo.hpp"

namespace Unicorn::Aux::Input::detail
{
	class ComponentImpl
	{
		public:
			const Utils::Id Id;
			const std::type_index Type;
			const ComponentInfo Info;
		private:
			ComponentImpl(Utils::Id &&id, std::type_index type, ComponentInfo &&info);
	};

	inline ComponentImpl::ComponentImpl(Utils::Id &&id, std::type_index type, ComponentInfo &&info) :
		Id(std::move(id)),
		Type(type),
		Info(std::move(info))
	{
	}
}

#endif
