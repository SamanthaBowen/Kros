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

#ifndef Kros_XrUi_Commands_InsertDelta_hpp
#define Kros_XrUi_Commands_InsertDelta_hpp

#include <memory>

#include "UseFeatureDelta.hpp"
#include "Kros/XrUi/Widgets/Features/TextFeature.hpp"

namespace Kros::XrUi::Commands
{
	class InsertAtDelta :
		public UseFeatureDelta<Widgets::Features::TextFeatureBase>
	{
		public:
			InsertAtDelta(const Utils::Text::any_text &text, const Utils::Text::any_text_iterator &position);

			virtual void Apply() override;
			virtual void Unapply() override;
		private:
			Utils::Text::any_text mText;
			Utils::Text::any_text_iterator mPosition;
	};
}

#endif
