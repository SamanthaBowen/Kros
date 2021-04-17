#ifndef Kros_XrUi_Widgets_Containers_FilledContainer_hpp
#define Kros_XrUi_Widgets_Containers_FilledContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Geometry/Box.hpp"
#include "Container.hpp"
#include "detail/SizeAllocation.hpp"

namespace Kros::XrUi::Widgets::Containers
{
	//! \brief Container that only contains one Widget which fills the container.
	class FilledContainer :
		public Container
	{
		public:
			FilledContainer();
			FilledContainer(Utils::Text::utf8 name);
			FilledContainer(Widget *widget);
			FilledContainer(std::unique_ptr<Widget> widget);
			virtual ~FilledContainer();

			/*!
				\brief Set a widget for this container.

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget);

			/*!
				\brief Set a widget for this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);

			/*!
				\brief Set a widget for this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			void AddWidget(std::unique_ptr<Widget> widget);

			template <typename W>
			void AddWidget(std::unique_ptr<W> widget);

			//! \brief Set a widget for this container without taking ownership of the widget.
			template <typename W, typename... Args>
			void AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args);

			virtual void RemoveWidget(Widget *widget) override;
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			boost::qvm::vec<detail::MaxSizeAllocation, 3> mSizeAllocations;

			void AddWidgetImpl(Widget *widget);
			void AddWidgetImpl(const std::shared_ptr<Widget> &widget);

			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints) override;
		
			virtual void HandleArrangementSemiresolvedSizeChanged
			(
				Widget *widget,
				const Styling::SizeSemiresolved &oldSemiresolvedSize, const Styling::SizeSemiresolved &newSemiresolvedSize
			)
			override;
			
			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateWidgetRules(Widget *widget);

			void InvalidateLayoutConstraints();
			void InvalidateLayout();

			void UpdateLayoutConstraints();
			void UpdateLayout();
	};

	inline Widget *FilledContainer::AddWidget(Widget *widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledContainer::AddWidget(const std::shared_ptr<Widget> &widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline void FilledContainer::AddWidget(std::unique_ptr<Widget> widget)
	{
		// TODO: Use AddEntity(unique_ptr).
		AddWidget(std::shared_ptr<Widget>(move(widget)));
	}

	template <typename W>
	inline void FilledContainer::AddWidget(std::unique_ptr<W> widget)
	{
		return AddWidget(std::unique_ptr<Widget>(std::move(widget)));
	}

	template <typename W, typename... Args>
	inline void FilledContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
	}
}

#endif
