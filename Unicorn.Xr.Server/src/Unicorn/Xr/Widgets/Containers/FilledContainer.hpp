#ifndef Unicorn_Xr_Widgets_Containers_FilledContainer_hpp
#define Unicorn_Xr_Widgets_Containers_FilledContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Container.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	//! \brief Container that only contains one Widget which fills the container.
	class FilledContainer :
		public Container
	{
		public:
			enum class SizeMode
			{
				Preferred,
				Maximized,
				Manual
			};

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

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, SizeMode sizeMode);

			/*!
				\brief Set a widget for this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget);

			/*!
				\brief Set a widget for this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			const std::shared_ptr<Widget> &AddWidget(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);

			/*!
				\brief Set a widget for this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			void AddWidget(std::unique_ptr<Widget> widget);

			/*!
				\brief Set a widget for this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			void AddWidget(std::unique_ptr<Widget> widget, SizeMode sizeMode);

			//! \brief Set a widget for this container without taking ownership of the widget.
			template <typename W, typename... Args>
			void AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args);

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

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			
			virtual void HandleWidgetReleased(Widget *widget) override;

			void UpdateSizeConstraints();
			void UpdateWidgetRules(Widget *widget);
			void UpdateWidgetSize(Widget *widget);
	};

	inline Widget *FilledContainer::AddWidget(Widget *widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline Widget *FilledContainer::AddWidget(Widget *widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledContainer::AddWidget(const std::shared_ptr<Widget> &widget)
	{
		AddWidgetImpl(widget);
		return widget;
	}

	inline const std::shared_ptr<Widget> &FilledContainer::AddWidget(const std::shared_ptr<Widget> &widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return widget;
	}

	inline void FilledContainer::AddWidget(std::unique_ptr<Widget> widget)
	{
		// TODO: Use AddEntity(unique_ptr).
		AddWidget(std::shared_ptr<Widget>(move(widget)));
	}

	inline void FilledContainer::AddWidget(std::unique_ptr<Widget> widget, SizeMode sizeMode)
	{
		// TODO: Use AddEntity(unique_ptr).
		AddWidget(std::shared_ptr<Widget>(move(widget)), sizeMode);
	}

	template <typename W, typename... Args>
	inline void FilledContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args &&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
	}
}

#endif
