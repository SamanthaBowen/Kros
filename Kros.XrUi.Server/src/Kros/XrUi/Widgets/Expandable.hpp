#ifndef Kros_XrUi_Widgets_Features_Expandable_hpp
#define Kros_XrUi_Widgets_Features_Expandable_hpp

#include "WrapperWidget.hpp"
#include "Containers/LinearContainer.hpp"
#include "Features/ToggleButton.hpp"

namespace Kros::XrUi::Widgets
{
	//! \brief A widget that shows a small preview widget, but can be expanded.
	class Expandable :
		public WrapperWidget<Containers::LinearContainer>
	{
		public:
			// TODO: Use unique_ptr?
			using WidgetFactory = std::shared_ptr<Widget>();

			Expandable
			(
				Utils::Text::utf8 name,
				std::function<WidgetFactory> previewFactory,
				std::function<WidgetFactory> expandedFactory
			);

			virtual ~Expandable() = default;
		private:
			Sources::WrapperSource<bool> mExpandedSource;

			std::shared_ptr<Features::ToggleButton> mExpandButton;
			std::shared_ptr<Widget> mExpanded;
			std::function<WidgetFactory> mPreviewFactory;
			std::function<WidgetFactory> mExpandedFactory;

			void HandleExpandedChanged(bool oldValue, bool newValue);
	};
}

#endif
