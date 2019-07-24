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

				Widget *AddWidget(Widget *widget, bool keepBox = false);
				Widget *AddWidget(Widget *widget, SizeMode sizeMode);
				Widget *AddWidget(Widget *widget, const Geometry::Box &box);

				template <typename W, typename... Args>
				std::shared_ptr<W> AddWidget(const std::shared_ptr<W> &widget, Args&&... args);

				template <typename W, typename... Args>
				void AddWidget(std::unique_ptr<W> &&widget, Args&&... args);

				template <typename W, typename... Args>
				std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args);

				virtual void RemoveWidget(Widget *widget) override;
				using BaseContainer::RemoveWidget;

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

				void AddWidgetImpl(Widget *widget, SizeMode sizeMode);
				void AddWidgetImpl(Widget *widget, bool keepBox);
				void AddWidgetImpl(Widget *widget, const Geometry::Box &box);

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
		inline Widget *FreeformContainer<BaseContainer>::AddWidget(Widget *widget, SizeMode sizeMode)
		{
			AddWidgetImpl(widget, sizeMode);
			return widget;
		}

		template <typename BaseContainer>
		inline Widget *FreeformContainer<BaseContainer>::AddWidget(Widget *widget, bool keepBox)
		{
			AddWidgetImpl(widget, keepBox);
			return widget;
		}

		template <typename BaseContainer>
		inline Widget *FreeformContainer<BaseContainer>::AddWidget(Widget *widget, const Geometry::Box &box)
		{
			AddWidgetImpl(widget, box);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline std::shared_ptr<W> FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			return BaseContainer::AddChild(widget);
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline void FreeformContainer<BaseContainer>::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			BaseContainer::AddChild(std::move(widget));
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline std::unique_ptr<W> &&FreeformContainer<BaseContainer>::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			return BaseContainer::AddChildUnowned(std::move(widget));
		}
	}
}

#endif
