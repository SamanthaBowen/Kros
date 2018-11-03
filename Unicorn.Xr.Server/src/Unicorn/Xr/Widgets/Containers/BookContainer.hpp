#ifndef Unicorn_Xr_Widgets_Containers_BookContainer_hpp
#define Unicorn_Xr_Widgets_Containers_BookContainer_hpp

#include "Container.hpp"
#include "Panel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class BookContainer :
		public Container
	{
		public:
			enum class SizeMode
			{
				Preferred,
				MaximizedPreferred,
				Manual
			};

			BookContainer
			(
				Flow::ContentDirection direction = Flow::ContentDirection::Next
			);

			BookContainer
			(
				const Utils::Text::utf8 &name,
				Flow::ContentDirection direction = Flow::ContentDirection::Next
			);

			template <typename W>
			W &&AddWidget(W &&widget);

			template <typename W>
			W &&AddWidget(W &&widget, size_t index);

			void RemoveWidget(Widget *widget);
			void RemoveWidget(const std::shared_ptr<Widget> &widget);

			SizeMode GetWidgetSizeMode(Widget *widget) const;
			void SetWidgetSizeMode(Widget *widget, SizeMode sizeMode);

			std::pair<ssize_t, ssize_t> GetTopPagesRange() const;
			void SetTopPagesRange(const std::pair<ssize_t, ssize_t> &range);
			void SetTopPagesRange(ssize_t begin, ssize_t end);

			ssize_t GetFirstTopPageIndex() const;
			void SetFirstTopPageIndex(ssize_t index);

			size_t GetTopPagesCount() const;
			void SetTopPagesCount(size_t count);

			Flow::ContentDirection GetDirection() const;
			void SetDirection(Flow::ContentDirection direction);

			template <typename H>
			boost::signals2::connection AddTopPagesRangeChangedHandler(H &&handler)
			{
				return mTopPagesRangeChanged.connect(std::forward<H>(handler));
			}
		protected:
			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			struct WidgetInfo
			{
				size_t Index;
				enum SizeMode SizeMode;

				explicit WidgetInfo
				(
					size_t index,
					enum SizeMode SizeMode
				);
			};

			boost::signals2::signal
			<
				void
				(
					const std::pair<ssize_t, ssize_t> &oldValue,
					const std::pair<ssize_t, ssize_t> &newValue
				)
			>
			mTopPagesRangeChanged;

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;
			std::vector<Widget*> mWidgetsIndexed;

			std::pair<ssize_t, ssize_t> mTopPagesRange;

			Flow::ContentDirection mDirection;

			virtual std::shared_ptr<Compartment> CreateCompartment(Widget *widget) const override;

			void AddWidgetImpl(Widget *widget);
			void AddWidgetImpl(Widget *widget, size_t index);
			void AddWidgetImpl(Widget *widget, size_t index, SizeMode sizeMode);

			virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleWidgetReleased(Widget *widget) override;

			size_t GetIndexFromPosition(const boost::qvm::vec<Geometry::Length, 3> &position) const;
			void UpdatePlacement();

			void UpdatePhysicalDirection();
			void UpdateSizeSpecs();
			void UpdateWidgetRules(const Widget *widget);
			void UpdateWidgetSize(const Widget *widget);
	};

	template <typename W>
	inline W &&BookContainer::AddWidget(W &&widget)
	{
		AddWidgetImpl(widget);
		return std::forward<W>(widget);
	}

	template <typename W>
	inline W &&BookContainer::AddWidget(W &&widget, size_t index)
	{
		AddWidgetImpl(widget, index);
		return std::forward<W>(widget);
	}

	inline void BookContainer::RemoveWidget(const std::shared_ptr<Widget> &widget)
	{
		RemoveWidget(widget.get());
	}
}

#endif
