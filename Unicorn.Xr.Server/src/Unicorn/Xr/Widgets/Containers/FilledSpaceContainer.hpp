#ifndef Unicorn_Xr_Widgets_Containers_FilledSpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_FilledSpaceContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"
#include "SpaceContainer.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class FilledSpaceContainer :
		public SpaceContainer
	{
		public:
			enum class SizeMode
			{
				Maximized,
				Manual
			};

			FilledSpaceContainer(const Utils::Text::utf8 &name);
			virtual ~FilledSpaceContainer();

			Widget *AddWidget(Widget *widget);
			Widget *AddWidget(Widget *widget, SizeMode sizeMode);
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

			virtual void RemoveWidget(Widget *widget) override;

			SizeMode GetWidgetSizeMode(Widget *widget) const;
			void SetWidgetSizeMode(Widget *widget, SizeMode sizeMode);
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			struct WidgetInfo
			{
				SizeMode SizeMode;

				explicit WidgetInfo(enum SizeMode sizeMode);
			};

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;

			void AddWidgetImpl(Widget *widget);
			void AddWidgetImpl(Widget *widget, SizeMode sizeMode);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

			virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateSizeSpecs();
			void UpdateWidgetRules(Widget *widget);
			void UpdateWidgetSize(Widget *widget);
	};

	inline Widget *FilledSpaceContainer::AddWidget(Widget *widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline Widget *FilledSpaceContainer::AddWidget(Widget *widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledSpaceContainer::AddWidget(const std::shared_ptr<Widget> &widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledSpaceContainer::AddWidget(const std::shared_ptr<Widget> &widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return widget;
	}
}

#endif
