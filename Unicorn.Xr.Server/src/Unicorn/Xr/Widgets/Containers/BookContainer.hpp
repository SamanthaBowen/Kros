#ifndef Unicorn_Xr_Widgets_Containers_BookContainer_hpp
#define Unicorn_Xr_Widgets_Containers_BookContainer_hpp

#include "Container.hpp"
#include "Panel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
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
			const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget);

			template <typename W>
			const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index);

			void RemoveWidget(const std::shared_ptr<Widget> &widget);

			SizeMode GetWidgetSizeMode(const std::shared_ptr<Widget> &widget) const;
			void SetWidgetSizeMode(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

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
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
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

			std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mWidgetInfos;
			std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;

			std::pair<ssize_t, ssize_t> mTopPagesRange;

			Flow::ContentDirection mDirection;

			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;

			void AddWidgetImpl(const std::shared_ptr<Widget> &widget);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index, SizeMode sizeMode);

			virtual void HandleWidgetSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
			virtual void HandleWidgetIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			virtual void HandleWidgetMovedOrResized(const std::shared_ptr<Widget> &widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleWidgetReleased(const std::shared_ptr<Widget> &widget) override;

			size_t GetIndexFromPosition(const boost::qvm::vec<double, 3> &position) const;
			void UpdatePlacement();

			void UpdatePhysicalDirection();
			void UpdateSizeSpecs();
			void UpdateWidgetRules(const std::shared_ptr<Widget> &widget);
			void UpdateWidgetSize(const std::shared_ptr<Widget> &widget);
	};

	template <typename W>
	const std::shared_ptr<W> &BookContainer::AddWidget(const std::shared_ptr<W> &widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	template <typename W>
	const std::shared_ptr<W> &BookContainer::AddWidget(const std::shared_ptr<W> &widget, size_t index)
	{
		AddWidgetImpl(widget, index);
		return widget;
	}
}
}
}
}

#endif
