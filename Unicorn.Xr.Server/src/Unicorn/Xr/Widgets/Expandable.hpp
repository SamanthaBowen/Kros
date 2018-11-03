#ifndef Unicorn_Xr_Widgets_Features_Expandable_hpp
#define Unicorn_Xr_Widgets_Features_Expandable_hpp

#include "Widget.hpp"
#include "Containers/LinearPanel.hpp"
#include "Features/ToggleButton.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	/*!
		\brief A widget that shows a small preview widget, but can be expanded.
	*/
	class Expandable :
		public Widget
	{
		public:
			// TODO: Use unique_ptr?
			using WidgetFactory = std::shared_ptr<Widget>();

			Expandable
			(
				const Utils::Text::utf8 &name,
				std::function<WidgetFactory> previewFactory,
				std::function<WidgetFactory> expandedFactory
			);

			virtual ~Expandable() = default;
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			Sources::WrapperSource<bool> mExpandedSource;

			std::unique_ptr<Containers::LinearPanel> mPanel;
			std::shared_ptr<Features::ToggleButton> mExpandButton;
			std::shared_ptr<Widget> mExpanded;
			std::function<WidgetFactory> mPreviewFactory;
			std::function<WidgetFactory> mExpandedFactory;

			void HandleExpandedChanged(bool oldValue, bool newValue);
	};
}
}
}

#endif
