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

#ifndef Kros_XrUi_Widgets_Features_detail_TableAttributeImpl_hpp
#define Kros_XrUi_Widgets_Features_detail_TableAttributeImpl_hpp

#include <Kros/Utils/Casts.hpp>

#include "TableImpl.hpp"

#include "Kros/XrUi/Widgets/Containers/FilledContainer.hpp"

namespace Kros::XrUi::Widgets::Features::detail
{
	class TableEntryImpl;
	class TableHeaderImpl;

	class TableAttributeImpl :
		public Widget
	{
		friend TableImpl;
		friend TableHeaderImpl;
		friend TableEntryImpl;

		public:
			TableAttributeImpl(Utils::Text::utf8 attributeName);
			~TableAttributeImpl();

			Widget* GetHeader();

			template <typename W>
			void SetHeader(W* header);

			template <typename W>
			void SetHeader(std::shared_ptr<W> header);

			template <typename W>
			void SetHeader(std::unique_ptr<W> header);
		private:
			TableImpl* mTable;
			
			Containers::FilledContainer mHeaderContainer;
			Widget* mHeader;

			void SetHeaderImpl(Widget* header);
			void SetHeaderImpl(std::shared_ptr<Widget> header);
			void SetHeaderImpl(std::unique_ptr<Widget> header);

			void UpdateHeaderCellPresentation();
			void UpdateSizeConstraints(size_t index);

			void HandleHeaderContainerSizeConstraints();
	};

	template <typename W>
	inline void TableAttributeImpl::SetHeader(W* header)
	{
		SetHeaderImpl(Utils::implicit_cast<Widget*>(header));
	}

	template <typename W>
	inline void TableAttributeImpl::SetHeader(std::shared_ptr<W> header)
	{
		SetHeaderImpl(Utils::implicit_cast<std::shared_ptr<Widget>>(move(header)));
	}

	template <typename W>
	inline void TableAttributeImpl::SetHeader(std::unique_ptr<W> header)
	{
		SetHeaderImpl(Utils::implicit_cast<std::unique_ptr<Widget>>(move(header)));
	}
}

#endif
