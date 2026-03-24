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

#ifndef Kros_XrUi_Input_detail_KeyButton
#define Kros_XrUi_Input_detail_KeyButton

#include "KeyFace.hpp"

#include "Kros/XrUi/Sources/StorageSource.hpp"
#include "Kros/XrUi/Widgets/WrapperWidget.hpp"
#include "Kros/XrUi/Widgets/Features/ToggleableHoldButton.hpp"

namespace Kros::XrUi::Input::detail
{
	class KeyButton :
		public Widgets::WrapperWidget<Widgets::Features::ToggleableHoldButton>
	{
		public:
			KeyButton
			(
				std::optional<Utils::Text::utf8> lv0 = std::nullopt,
				std::optional<Utils::Text::utf8> lv1 = std::nullopt,
				std::optional<Utils::Text::utf8> lv2 = std::nullopt,
				std::optional<Utils::Text::utf8> lv3 = std::nullopt,
				double heightRatio = 1,
				double widthRatio = 1
			);

			bool GetIsPressed() const;
			std::shared_ptr<Sources::Source<bool>> GetIsPressedSource();

			template <typename H>
			boost::signals2::connection AddIsPressedChangedHandler(H &&handler)
			{
				return
					mInnerWidget->AddValueChangedHandler
					(
						[ h { std::forward<H>(handler) } ]
						(auto &&o, auto &&n)
						{
							h(*o, *n);
						}
					);
			}

			std::shared_ptr<Sources::Source<bool>> GetIsToggledSource();
			void SetIsToggledSource(std::shared_ptr<Sources::Source<bool>> source);

			std::shared_ptr<Sources::Source<std::optional<Utils::Text::utf8>>> GetOverrideLabelSource();
			void SetOverrideLabel(std::optional<Utils::Text::utf8> overrideLabel);
		private:
			std::unique_ptr<KeyFace> mFace;

			std::optional<Utils::Text::utf8> mTextLevel0;
			std::optional<Utils::Text::utf8> mTextLevel1;
			std::optional<Utils::Text::utf8> mTextLevel2;
			std::optional<Utils::Text::utf8> mTextLevel3;

			std::shared_ptr<Sources::StorageSource<std::optional<Utils::Text::utf8>>> mTextOverrideSource;
			boost::signals2::scoped_connection mTextOverrideChangedConnection;
	};

	inline bool KeyButton::GetIsPressed() const
	{
		return mInnerWidget->GetValue();
	}

	inline std::shared_ptr<Sources::Source<bool>> KeyButton::GetIsPressedSource()
	{
		return mInnerWidget->GetSource();
	}
}

#endif
