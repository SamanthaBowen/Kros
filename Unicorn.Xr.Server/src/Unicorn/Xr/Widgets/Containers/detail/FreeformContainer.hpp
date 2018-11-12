#ifndef Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"

namespace Unicorn::Xr::Widgets
{
	class Compartment;
	class Widget;

	namespace Containers::detail
	{
		template <typename BaseContainer>
		class FreeformContainer :
			public BaseContainer
		{
			public:
				enum class SizeMode
				{
					Preferred,
					Manual
				};

				FreeformContainer(const Utils::Text::utf8 &name);
				virtual ~FreeformContainer();

				template <typename W>
				W *AddWidget(W *widget, bool keepBox = false);

				template <typename W>
				W *AddWidget(W *widget, SizeMode sizeMode);

				template <typename W>
				W *AddWidget(W *widget, const Geometry::Box &box);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, bool keepBox = false);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, const Geometry::Box &box);

				virtual void RemoveWidget(Widget *widget) override;
				void RemoveWidget(const std::shared_ptr<Widget> &widget);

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

				template <typename WPtr>
				void AddWidgetImpl(WPtr widget, SizeMode sizeMode);

				template <typename WPtr>
				void AddWidgetImpl(WPtr widget, bool keepBox);

				template <typename WPtr>
				void AddWidgetImpl(WPtr widget, const Geometry::Box &box);

				virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
				virtual void HandleWidgetReleased(Widget *widget) override;

				void ConstrainWidget(Widget *widget);
				void UpdateSizeSpecs();
				void UpdateWidgetRules(Widget *widget);
				void UpdateWidgetSize(Widget *widget);
		};

		template <typename BaseContainer>
		inline FreeformContainer<BaseContainer>::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
			SizeMode(sizeMode)
		{
		}

		template <typename BaseContainer>
		template <typename W>
		inline W *FreeformContainer<BaseContainer>::AddWidget(W *widget, SizeMode sizeMode)
		{
			AddWidgetImpl<Widget*>(widget, sizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		inline W *FreeformContainer<BaseContainer>::AddWidget(W *widget, bool keepBox)
		{
			AddWidgetImpl<Widget*>(widget, keepBox);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		inline W *FreeformContainer<BaseContainer>::AddWidget(W *widget, const Geometry::Box &box)
		{
			AddWidgetImpl<Widget*>(widget, box);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		inline const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode)
		{
			AddWidgetImpl<const std::shared_ptr<Widget> &>(widget, sizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		inline const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, bool keepBox)
		{
			AddWidgetImpl<const std::shared_ptr<Widget> &>(widget, keepBox);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		inline const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, const Geometry::Box &box)
		{
			AddWidgetImpl<const std::shared_ptr<Widget> &>(widget, box);
			return widget;
		}

		template <typename BaseContainer>
		inline void FreeformContainer<BaseContainer>::RemoveWidget(const std::shared_ptr<Widget> &widget)
		{
			RemoveWidget(widget.get());
		}
	}
}

#endif
