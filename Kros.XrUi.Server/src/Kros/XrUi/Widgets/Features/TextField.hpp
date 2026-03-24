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

#ifndef Kros_XrUi_Widgets_Features_TextField_hpp
#define Kros_XrUi_Widgets_Features_TextField_hpp

#include "BasicTextFeature.hpp"

#include "Kros/XrUi/detail/Parts/Bracket.hpp"
#include "Kros/XrUi/detail/Parts/InsideOutCube.hpp"

namespace Kros::XrUi::Widgets::Features
{
	//! \brief A text box that binds to text that can write to the text if permitted.
	class TextField :
		public BasicTextFeature
	{
		public:
			TextField();
			TextField(Utils::Text::utf8 name);
			TextField(Utils::Text::utf8 name, Utils::Text::utf8 value);
			TextField(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<Utils::Text::utf8>> source);

			template <typename U>
			TextField(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<U>> source) :
				TextField(std::move(name), std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(std::move(source)))
			{
			}
		protected:
			std::unique_ptr<XrUi::detail::Parts::Bracket> mBracket00;
			std::unique_ptr<XrUi::detail::Parts::Bracket> mBracket01;
			std::unique_ptr<XrUi::detail::Parts::Bracket> mBracket10;
			std::unique_ptr<XrUi::detail::Parts::Bracket> mBracket11;
			
			TextField(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<Utils::Text::utf8>> source, bool isMultiline);

			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveTextFlowChanged(const Styling::Flow &oldTextFlow, const Styling::Flow &newTextFlow) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::InsideOutCube> mPaper;
			
			void UpdateBrackets();
	};
}

#endif
