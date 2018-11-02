#ifndef Unicorn_Xr_Widgets_Containers_FilledSpace_hpp
#define Unicorn_Xr_Widgets_Containers_FilledSpace_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Space.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class FilledSpace :
		public Space
	{
		public:
			enum class SizeMode
			{
				Maximized,
				Manual
			};

			FilledSpace(const Utils::Text::utf8 &name);
			virtual ~FilledSpace();

			template <typename W>
			W &&AddWidget(W &&widget);

			template <typename W>
			W &&AddWidget(W &&widget, SizeMode sizeMode);

			void RemoveWidget(Widget *widget);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);

			SizeMode GetWidgetSizeMode(const std::shared_ptr<Widget> &widget) const;
			void SetWidgetSizeMode(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);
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
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget);
			void AddWidgetImpl(Widget *widget, SizeMode sizeMode);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

			virtual void HandleWidgetSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs) override;
			virtual void HandleWidgetIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			virtual void HandleWidgetMovedOrResized(const std::shared_ptr<Widget> &widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
			virtual void HandleWidgetReleased(const std::shared_ptr<Widget> &widget) override;

			void UpdateSizeSpecs();
			void UpdateWidgetRules(const std::shared_ptr<Widget> &widget);
			void UpdateWidgetSize(const std::shared_ptr<Widget> &widget);
	};

	template <typename W>
	W &&FilledSpace::AddWidget(W &&widget)
	{
		AddWidgetImpl(widget);
		return std::forward<W>(widget);
	}

	template <typename W>
	W &&FilledSpace::AddWidget(W &&widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return std::forward<W>(widget);
	}
}
}
}
}

#endif
