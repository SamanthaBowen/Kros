#ifndef Kros_XrUi_Widgets_Features_TableHeader_hpp
#define Kros_XrUi_Widgets_Features_TableHeader_hpp

#include <Kros/Utils/deref.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"
#include "TableHeaderImpl.hpp"

namespace Kros::XrUi::Widgets::Features
{
	template <typename Collection>
	class Table;

	template <typename Iterator>
	class TableAttribute;

	namespace detail
	{
		template <typename Iterator>
		class TableHeader :
			public TableHeaderImpl
		{
			template <typename Collection>
			friend class Features::Table;

			private:
				TableHeader();
		};
	}
}

#endif
