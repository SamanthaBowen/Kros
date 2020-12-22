#ifndef Unicorn_Xr_Widgets_Containers_LinearContainer_hpp
#define Unicorn_Xr_Widgets_Containers_LinearContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Layout/Alignment.hpp"
#include "Unicorn/Xr/Layout/LinearAlignment.hpp"

#include "Unicorn/Xr/Styling/DirectionSpec.hpp"
#include "Unicorn/Xr/Styling/Gravity.hpp"

#include "Container.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	namespace detail
	{
		class DefaultFramePaddingSource;
	}
	
	//! \brief A linear container where the Widgets are arranged in a line.
	class LinearContainer :
		public Container
	{
		public:
			enum class AcrossSizeMode
			{
				Preferred,
				Max, // TODO: Rename to Maximize
				Manual
			};

			enum class AlongSizeMode
			{
				Preferred,
				Max, // TODO: Rename to Maximize
				MaximizedManual,
				Manual
			};

			LinearContainer
			(
				Utils::Text::utf8 name,
				Styling::DirectionSpec direction = Styling::DirectionSpec::NextLine,
				Styling::LinearGravitySpec gravity = Styling::LinearGravitySpec::Start
			);

			LinearContainer
			(
				Styling::DirectionSpec direction = Styling::DirectionSpec::NextLine,
				Styling::LinearGravitySpec gravity = Styling::LinearGravitySpec::Start
			);

			LinearContainer(Styling::LinearGravitySpec gravity);

			virtual ~LinearContainer();

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, const Layout::Alignment &alignment);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index, const Layout::Alignment &alignment);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, AlongSizeMode alongSizeMode);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, AcrossSizeMode acrossSizeMode);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);

			//! \brief Add a widget to this container without taking ownership of the widget.
			Widget *AddWidget(Widget *widget, size_t index, AcrossSizeMode acrossSizeMode);

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget
			(
				Widget *widget,
				const Layout::Alignment &alignment,
				AlongSizeMode alongSizeMode,
				AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
			);

			/*!
				\brief Add a widget to this container

				Like the raw pointer overload of AddChild, this overload does not take ownership of widget.
			*/
			Widget *AddWidget
			(
				Widget *widget,
				size_t index,
				const Layout::Alignment &alignment,
				AlongSizeMode alongSizeMode,
				AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
			);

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
			void RemoveWidget(size_t index);
			using Container::RemoveWidget;

			Widget *GetWidgetByIndex(size_t index) const;

			size_t GetIndexOfWidget(Widget *widget) const;
			void SetIndexOfWidget(Widget *widget, size_t index);

			void SetWidgetAlignment(Widget *widget, const Layout::Alignment &alignment);

			AlongSizeMode GetWidgetAlongSizeMode(Widget *widget) const;
			void SetWidgetAlongSizeMode(Widget *widget, AlongSizeMode alongSizeMode);

			AcrossSizeMode GetWidgetAcrossSizeMode(Widget *widget) const;
			void SetWidgetAcrossSizeMode(Widget *widget, AcrossSizeMode acrossSizeMode);

			Styling::DirectionSpec GetSpecifiedDirection() const;
			void SetSpecifiedDirection(Styling::DirectionSpec direction);
			Styling::Direction GetEffectiveDirection() const;
			
			template <typename Handler>
			boost::signals2::connection AddEffectiveDirectionChangedHandler(Handler &&handler) { return mDirectionEffectiveChanged.connect(std::forward<Handler>(handler)); }
			
			Styling::LinearGravitySpec GetSpecifiedGravity() const;
			void SetSpecifiedGravity(Styling::LinearGravitySpec gravity);
			Styling::LinearGravity GetEffectiveGravity() const;
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			struct WidgetInfo
			{
				size_t Index;
				Layout::Alignment Alignment;
				AlongSizeMode AlongSizeMode;
				AcrossSizeMode AcrossSizeMode;
				boost::qvm::vec<Geometry::Length, 3> ReleasedSize;

				explicit WidgetInfo
				(
					size_t index,
					const Layout::Alignment &alignment,
					enum AlongSizeMode alongSizeMode,
					enum AcrossSizeMode acrossSizeMode
				);
			};
			
			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>> CreateDefaultDefaultFramePaddingSource();

			std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;

			// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
			std::vector<Widget*> mWidgetsIndexed;

			boost::signals2::signal<void (Styling::Direction oldDirection, Styling::Direction newDirection)> mDirectionEffectiveChanged;
			
			Styling::DirectionSpec mDirectionSpecified;
			Styling::LinearGravitySpec mGravitySpecified;
			Styling::StylePseudoTagSwitch<2> mStyleDirectionSwitch;

			bool mPlacementInvalidated;

			void AddWidgetImpl(Widget *widget, const Layout::Alignment &alignment);
			void AddWidgetImpl(Widget *widget, size_t index, const Layout::Alignment &alignment);
			void AddWidgetImpl(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);
			void AddWidgetImpl(Widget *widget, size_t index, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);

			void AddWidgetImpl
			(
				Widget *widget,
				const Layout::Alignment &alignment,
				AlongSizeMode alongSizeMode,
				AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
			);

			void AddWidgetImpl
			(
				Widget *widget,
				size_t index,
				const Layout::Alignment &alignment,
				AlongSizeMode alongSizeMode,
				AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
			);

			virtual void HandleArrangementBoxChanged(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
			virtual void HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints) override;
			virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
			
			virtual void HandleWidgetReleased(Widget *widget) override;

			virtual void UpdateLayoutImpl() override;

			void InvalidatePlacement();
			void UpdatePlacement();

			void OnEffectiveDirectionChanged(Styling::Direction oldDirection, Styling::Direction newDirection);
			void UpdateEffectiveDirection();
			void UpdateWidgetReleasedSize(Widget *widget, const Geometry::Size &widgetSize);
			void UpdateAlongMaximizedWidgets();
			void UpdateSizeConstraints();
			void UpdateWidgetRules(Widget *widget);
			void UpdateWidgetSize(Widget *widget);
	};

	inline Widget *LinearContainer::AddWidget(Widget *widget)
	{
		return AddWidget(widget, Layout::Alignment::CenterBack);
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, size_t index)
	{
		return AddWidget(widget, index, Layout::Alignment::CenterBack);
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, const Layout::Alignment &alignment)
	{
		AddWidgetImpl(widget, alignment);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, size_t index, const Layout::Alignment &alignment)
	{
		AddWidgetImpl(widget, index, alignment);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode)
	{
		AddWidgetImpl(widget, alongSizeMode, acrossSizeMode);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget
	(
		Widget *widget,
		AlongSizeMode alongSizeMode
	)
	{
		return AddWidget(widget, alongSizeMode, AcrossSizeMode::Max);
	}

	inline Widget *LinearContainer::AddWidget
	(
		Widget *widget,
		AcrossSizeMode acrossSizeMode
	)
	{
		return AddWidget(widget, AlongSizeMode::Preferred, acrossSizeMode);
	}

	inline Widget *LinearContainer::AddWidget(Widget *widget, size_t index, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode)
	{
		AddWidgetImpl(widget, index, alongSizeMode, acrossSizeMode);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget
	(
		Widget *widget,
		size_t index,
		AcrossSizeMode acrossSizeMode
	)
	{
		return AddWidget(widget, index, AlongSizeMode::Preferred, acrossSizeMode);
	}

	inline Widget *LinearContainer::AddWidget
	(
		Widget *widget,
		const Layout::Alignment &alignment,
		AlongSizeMode alongSizeMode,
		AcrossSizeMode acrossSizeMode
	)
	{
		AddWidgetImpl(widget, alignment, alongSizeMode, acrossSizeMode);
		return widget;
	}

	inline Widget *LinearContainer::AddWidget
	(
		Widget *widget,
		size_t index,
		const Layout::Alignment &alignment,
		AlongSizeMode alongSizeMode,
		AcrossSizeMode acrossSizeMode
	)
	{
		AddWidgetImpl(widget, index, alignment, alongSizeMode, acrossSizeMode);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::shared_ptr<W> LinearContainer::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChild(widget);
	}

	template <typename W, typename... Args>
	inline void LinearContainer::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		AddChild(std::move(widget));
	}

	template <typename W, typename... Args>
	inline const std::unique_ptr<W> &LinearContainer::AddWidgetUnowned(const std::unique_ptr<W> &widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return widget;
	}

	template <typename W, typename... Args>
	inline std::unique_ptr<W> &&LinearContainer::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
	{
		AddWidget(widget.get(), std::forward<Args>(args)...);
		return AddChildUnowned(std::move(widget));
	}
}

#endif
