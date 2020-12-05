#ifndef Unicorn_Xr_Widgets_Containers_BookContainer_hpp
#define Unicorn_Xr_Widgets_Containers_BookContainer_hpp

#include "Container.hpp"

#include "Unicorn/Xr/Styling/DirectionSpec.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	//! \brief Container that presents its Widgets like pages of a book.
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
				Utils::Text::utf8 name,
				Styling::DirectionSpec direction = Styling::DirectionSpec::Next
			);

			BookContainer
			(
				Styling::DirectionSpec direction = Styling::DirectionSpec::Next
			);

			/*!
				\brief Add a widget to the end of this container.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget);

			/*!
				\brief Add a widget to this container at an index.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, size_t index);

			/*!
				\brief Add a widget to the end of this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);

			/*!
				\brief Add a widget to this container at an index.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget, size_t index);

			//! \brief Add a widget to the end of this container without taking ownership of the widget.
			template <typename W>
			std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget);

			//! \brief Add a widget to this container at an index without taking ownership of the widget.
			template <typename W>
			std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, size_t index);

			virtual void RemoveWidget(Widget *widget) override;

			SizeMode GetWidgetSizeMode(Widget *widget) const;
			void SetWidgetSizeMode(Widget *widget, SizeMode sizeMode);

			std::pair<ssize_t, ssize_t> GetTopPagesRange() const;
			void SetTopPagesRange(const std::pair<ssize_t, ssize_t> &range);
			void SetTopPagesRange(ssize_t begin, ssize_t end);

			ssize_t GetFirstTopPageIndex() const;
			void SetFirstTopPageIndex(ssize_t index);

			size_t GetTopPagesCount() const;
			void SetTopPagesCount(size_t count);

			Styling::DirectionSpec GetSpecifiedDirection() const;
			void SetSpecifiedDirection(Styling::DirectionSpec direction);
			
			Styling::Direction GetEffectiveDirection() const;

			template <typename H>
			boost::signals2::connection AddTopPagesRangeChangedHandler(H &&handler)
			{
				return mTopPagesRangeChanged.connect(std::forward<H>(handler));
			}
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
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

			Styling::DirectionSpec mDirectionSpecified;

			template <typename WPtr>
			void AddWidgetImpl(WPtr widget);
			template <typename WPtr>
			void AddWidgetImpl(WPtr widget, size_t index);
			template <typename WPtr>
			void AddWidgetImpl(WPtr widget, size_t index, SizeMode sizeMode);

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			
			virtual void HandleWidgetReleased(Widget *widget) override;

			size_t GetIndexFromPosition(const boost::qvm::vec<Geometry::Length, 3> &position) const;
			void UpdatePlacement();

			void UpdateEffectiveDirection();
			void UpdateSizeConstraints();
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
	inline std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget)
	{
		AddWidget(widget.get());
		return std::forward<std::unique_ptr<W>>(widget);
	}

	template <typename W>
	inline std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, size_t index)
	{
		AddWidget(widget.get(), index);
		return std::forward<std::unique_ptr<W>>(widget);
	}
}

#endif
