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

#ifndef Kros_XrUi_Input_detail_KeyFace
#define Kros_XrUi_Input_detail_KeyFace

#include <optional>
#include <boost/signals2/connection.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"
#include "Kros/XrUi/Widgets/Features/Label.hpp"

namespace Kros::XrUi::Input::detail
{
	class KeyButton;

	class KeyFace :
		public Widgets::Widget
	{
		friend class detail::KeyButton;

		public:
			virtual ~KeyFace() = default;
		private:
			std::unique_ptr<Widgets::Features::Label> mLabel0;
			std::unique_ptr<Widgets::Features::Label> mLabel1;
			std::unique_ptr<Widgets::Features::Label> mLabel2;
			std::unique_ptr<Widgets::Features::Label> mLabel3;

			KeyFace();

			void SetLabelValues
			(
				std::optional<Utils::Text::utf8> lv0,
				std::optional<Utils::Text::utf8> lv1,
				std::optional<Utils::Text::utf8> lv2,
				std::optional<Utils::Text::utf8> lv3
			);

			virtual void HandleThemeChanged() override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			virtual void HandleSizeChanged
			(
				const Geometry::Size &oldSize, const Geometry::Size &newSize
			) override;

			void UpdateLabelValueInternal
			(
				std::unique_ptr<Widgets::Features::Label> &label,
				std::optional<Utils::Text::utf8> value
			);

			void UpdateLabelSizes();
			void UpdateLabelArrangement();
	};
}

#endif
