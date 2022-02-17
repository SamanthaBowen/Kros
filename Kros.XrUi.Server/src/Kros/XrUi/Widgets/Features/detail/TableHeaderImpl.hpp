#ifndef Kros_XrUi_Widgets_Features_detail_TableHeaderImpl_hpp
#define Kros_XrUi_Widgets_Features_detail_TableHeaderImpl_hpp

#include "TableImpl.hpp"

namespace Kros::XrUi::Widgets::Features::detail
{
	class TableHeaderImpl :
		public Widget
	{
		friend TableImpl;
		friend TableAttributeImpl;

		public:
			TableHeaderImpl();
			~TableHeaderImpl();
		private:
			TableImpl* mTable;

			void UpdateSizeConstraints();
	};
}

#endif
