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

			Widget *AddWidget(Widget *widget);
			Widget *AddWidget(Widget *widget, size_t index);

			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget, size_t index);

			template <typename W>
			std::unique_ptr<W> &&AddWidget(std::unique_ptr<W> &&widget);
			template <typename W>
			std::unique_ptr<W> &&AddWidget(std::unique_ptr<W> &&widget, size_t index);

			virtual void RemoveWidget(Widget *widget) override;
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

			virtual std::unique_ptr<Compartment> CreateCompartment(Widget *widget) const override;

			template <typename WPtr>
			void AddWidgetImpl(WPtr widget);
			template <typename WPtr>
			void AddWidgetImpl(WPtr widget, size_t index);
			template <typename WPtr>
			void AddWidgetImpl(WPtr widget, size_t index, SizeMode sizeMode);

			virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleWidgetReleased(Widget *widget) override;

			size_t GetIndexFromPosition(const boost::qvm::vec<Geometry::Length, 3> &position) const;
			void UpdatePlacement();

			void UpdatePhysicalDirection();
			void UpdateSizeSpecs();
			void UpdateWidgetRules(Widget *widget);
			void UpdateWidgetSize(Widget *widget);
	};

	inline Widget *BookContainer::AddWidget(Widget *widget)
	{
		AddWidgetImpl<Widget*>(widget);
		return widget;
	}

	inline Widget *BookContainer::AddWidget(Widget *widget, size_t index)
	{
		AddWidgetImpl<Widget*>(widget, index);
		return widget;
	}

	inline const std::shared_ptr<Widget> &BookContainer::AddWidget(const std::shared_ptr<Widget> &widget)
	{
		AddWidgetImpl<const std::shared_ptr<Widget> &>(widget);
		return widget;
	}

	inline const std::shared_ptr<Widget> &BookContainer::AddWidget(const std::shared_ptr<Widget> &widget, size_t index)
	{
		AddWidgetImpl<const std::shared_ptr<Widget> &>(widget, index);
		return widget;
	}

	template <typename W>
	inline std::unique_ptr<W> &&AddWidget(std::unique_ptr<W> &&widget)
	{
		AddWidget(widget.get());
		return std::forward<std::unique_ptr<W>>(widget);
	}

	template <typename W>
	inline std::unique_ptr<W> &&AddWidget(std::unique_ptr<W> &&widget, size_t index)
	{
		AddWidget(widget.get(), index);
		return std::forward<std::unique_ptr<W>>(widget);
	}

	inline void BookContainer::RemoveWidget(const std::shared_ptr<Widget> &widget)
	{
		RemoveWidget(widget.get());
	}
}

#endif
