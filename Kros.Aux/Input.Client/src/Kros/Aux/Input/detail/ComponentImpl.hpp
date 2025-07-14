#ifndef Kros_Aux_Input_detail_ComponentImpl_hpp
#define Kros_Aux_Input_detail_ComponentImpl_hpp

#include "../ComponentInfo.hpp"

namespace Kros::Aux::Input::detail
{
	class ComponentImpl
	{
		public:
			const Core::Id Id;
			const std::type_index Type;
			const ComponentInfo Info;

			ComponentImpl(Core::Id id, std::type_index type, ComponentInfo info);
	};

	inline ComponentImpl::ComponentImpl(Core::Id id, std::type_index type, ComponentInfo info) :
		Id(std::move(id)),
		Type(type),
		Info(std::move(info))
	{
	}
}

#endif
