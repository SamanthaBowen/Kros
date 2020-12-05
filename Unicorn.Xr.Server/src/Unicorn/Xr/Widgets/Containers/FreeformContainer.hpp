#ifndef Unicorn_Xr_Widgets_Containers_FreeformContainer_hpp
#define Unicorn_Xr_Widgets_Containers_FreeformContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"

#include "Container.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	//! \brief Container with Widgets that can be placed arbitrarily by the programmer or, optionally, the user.
	class FreeformContainer :
		public Container
	{
		public:
			enum class SizeMode
			{
				Preferred,
				Manual
			};

			FreeformContainer();
			FreeformContainer(Utils::Text::utf8 name);
			virtual ~FreeformContainer();

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, bool keepBox = false);

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, SizeMode sizeMode);

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget(Widget *widget, const Geometry::Box &box);

			/*!
				\brief Add a widget to this container.

				Like the shared pointer overload of AddChild, this overload takes shared ownership of widget.
			*/
			template <typename W, typename... Args>
			std::shared_ptr<W> AddWidget(const std::shared_ptr<W> &widget, Args&&... args);

			/*!
				\brief Add a widget to this container.

				Like the unique pointer overload of AddChild, this overload takes exclusive ownership of widget.
			*/
			template <typename W, typename... Args>
			void AddWidget(std::unique_ptr<W> &&widget, Args&&... args);

			//! \brief Add a widget to this container without taking ownership of the widget.
			template <typename W, typename... Args>
			const std::unique_ptr<W> &AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args);

			//! \brief Add a widget to this container without taking ownership of the widget.
			template <typename W, typename... Args>
			std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args);

			virtual void RemoveWidget(Widget *widget) override;
			using Container::RemoveWidget;

			SizeMode GetWidgetSizeMode(Widget *widget) const;
			void SetWidgetSizeMode(Widget *widget, SizeMode sizeMode);

			boost::qvm::vec<bool, 3> GetArrangeableDimensions() const;
			void SetArrangeableDimensions(boost::qvm::vec<bool, 3> arrangeableDimensions);
			void SetArrangeableDimensions(bool x, bool y, bool z);
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			struct WidgetInfo
			{
				SizeMode SizeMode;

				explicit WidgetInfo(enum SizeMode sizeMode);
			};
			
			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultFramePaddingSource();

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;
			boost::qvm::vec<bool, 3> mArrangeableDimensions;

			void AddWidgetImpl(Widget *widget, SizeMode sizeMode);
			void AddWidgetImpl(Widget *widget, bool keepBox);
			void AddWidgetImpl(Widget *widget, const Geometry::Box &box);

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			
			virtual void HandleWidgetReleased(Widget *widget) override;

			void ConstrainWidget(Widget *widget);
			void ConstrictDimensions(Geometry::Box &box) const;
			void UpdateSizeConstraints();
			void UpdateWidgetRules(Widget *widget);
			void UpdateWidgetSize(Widget *widget);
	};

	inline FreeformContainer::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
		SizeMode(sizeMode)
	{
	}

	inline void FreeformContainer::SetArrangeableDimensions(bool x, bool y, bool z)
	{
		SetArrangeableDimensions({ x, y, z });
	}

	inline Widget *FreeformContainer::AddWidget(Widget *widget, SizeMode sizeMode)
	{
		AddWidgetImpl(widget, sizeMode);
		return widget;
	}

	inline Widget *FreeformContainer::AddWidget(Widget *widget, bool keepBox)
	{
		AddWidgetImpl(widget, keepBox);
		return widget;
	}

	inline Widget *FreeformContainer::AddWidget(Widget *widget, const Geometry::Box &box)
	{
		AddWidgetImpl(widget, box);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::shared_ptr<W> FreeformContainer::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChild(widget);
	}

	template <typename W, typename... Args>
	inline void FreeformContainer::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		AddChild(std::move(widget));
	}

	template <typename W, typename... Args>
	inline const std::unique_ptr<W> &FreeformContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::unique_ptr<W> &&FreeformContainer::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChildUnowned(std::move(widget));
	}
}

#endif
