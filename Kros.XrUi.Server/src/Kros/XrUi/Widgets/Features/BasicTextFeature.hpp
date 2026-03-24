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

#ifndef Kros_XrUi_Widgets_Features_BasicTextFeature_hpp
#define Kros_XrUi_Widgets_Features_BasicTextFeature_hpp

#include <Kros/Utils/Text/utf.hpp>

#include "TextFeature.hpp"
#include "Kros/XrUi/Layout/Alignment.hpp"
#include "Kros/XrUi/Layout/Direction.hpp"
#include "Kros/XrUi/Styling/FlowSpec.hpp"
#include "Kros/XrUi/Scenes/Text2d/TextBlock.hpp"

#include "Feature.hpp"

namespace Kros::XrUi
{
	namespace detail
	{
		class Theme;
	}

	namespace Widgets::Features
	{
		//! \brief Basic class of simple UTF-8 text features.
		class BasicTextFeature :
			public TextFeature<Utils::Text::utf8>
		{
			public:
				enum class OverflowMode
				{
					ScaleEachLine,
					// TODO: Ellipsis,
				};

				BasicTextFeature
				(
					const Utils::Text::utf8 &name,
					std::shared_ptr<Sources::Source<Utils::Text::utf8>> source,
					bool isMultiline = true
				);

				virtual ~BasicTextFeature() = default;

				virtual Utils::Text::any_text_iterator GetCaretTextPosition(boost::qvm::vec<Geometry::Length, 3> spacePosition) override;
				virtual boost::qvm::vec<Geometry::Length, 3> GetCaretSpacePosition(const Utils::Text::any_text_iterator &textPosition) const override;

				virtual Utils::Text::any_text_iterator GetOffsetTextPosition
				(
					const Utils::Text::any_text_iterator &textPosition,
					Layout::Direction direction, Input::TextUnit unit
				) override;

				virtual Geometry::Length GetFontSize(const Utils::Text::any_text_iterator &textPosition) const override;
				virtual Layout::Flow GetTextDirectionAt(const Utils::Text::any_text_iterator &textPosition) const override;

				Layout::Alignment GetAlignment() const;
				void SetAlignment(const Layout::Alignment &alignment);

				Styling::FlowSpec GetSpecifiedTextFlow() const;
				void SetSpecifiedTextFlow(const Styling::FlowSpec &textFlow);
				Styling::Flow GetEffectiveTextFlow() const;

				OverflowMode GetOverflowMode() const;
				void SetOverflowMode(OverflowMode overflowMode);
			protected:
				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
				virtual void HandleThemeChanged() override;
				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				
				virtual void HandleEffectiveTextFlowChanged(const Styling::Flow &oldTextFlow, const Styling::Flow &newTextFlow) {}
			private:
				bool mIsMultiline;

				std::unique_ptr<Scenes::Text2d::TextBlock> mTextBlock;
				Sources::WrapperSource<Layout::Alignment> mAlignmentSource;
				Sources::WrapperSource<Styling::FlowSpec> mTextFlowSpecifiedSource;
				Sources::WrapperSource<OverflowMode> mOverflowModeSource;

				virtual void HandleValueChanged(const std::optional<Utils::Text::utf8> &oldValue, const std::optional<Utils::Text::utf8> &newValue) override;

				boost::qvm::vec<Geometry::Length, 3> CalculatePreferredSize() const;

				void UpdateContents(const std::optional<Utils::Text::utf8> &contents);

				void UpdateLineAlignment();
				void UpdateZAlignment();
				void UpdateOverflow();
				void UpdateSizeConstraints();
				
				void OnSpecifiedTextFlowChanged(const Styling::FlowSpec &oldTextFlow, const Styling::FlowSpec &newTextFlow);
				void OnEffectiveTextFlowChanged(const Styling::Flow &oldTextFlow, const Styling::Flow &newTextFlow);
		};
	}
}

#endif
