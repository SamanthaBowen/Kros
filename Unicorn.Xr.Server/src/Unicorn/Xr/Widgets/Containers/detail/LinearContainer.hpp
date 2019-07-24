#ifndef Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>

#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Flow/ContentLinearPosition.hpp"
#include "Unicorn/Xr/Geometry/Box.hpp"

namespace Unicorn::Xr::Widgets
{
	class Compartment;
	class Widget;

	namespace Containers::detail
	{
		template <typename BaseContainer>
		class LinearContainer :
			public BaseContainer
		{
			public:
				enum class AcrossSizeMode
				{
					Preferred,
					Max,
					Manual
				};

				enum class AlongSizeMode
				{
					Preferred,
					Max,
					MaximizedManual,
					Manual
				};

				LinearContainer
				(
					const Utils::Text::utf8 &name,
					Flow::ContentDirection direction = Flow::ContentDirection::NextLine,
					Flow::ContentLinearPosition gravity = Flow::ContentLinearPosition::Start
				);

				virtual ~LinearContainer();

				// TODO: Split into Inline version and void-returning Impl Versions.

				Widget *AddWidget(Widget *widget);
				Widget *AddWidget(Widget *widget, size_t index);
				Widget *AddWidget(Widget *widget, const Flow::ContentAlignment &alignment);
				Widget *AddWidget(Widget *widget, size_t index, const Flow::ContentAlignment &alignment);
				Widget *AddWidget(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);
				Widget *AddWidget(Widget *widget, AlongSizeMode alongSizeMode);
				Widget *AddWidget(Widget *widget, AcrossSizeMode acrossSizeMode);

				Widget *AddWidget
				(
					Widget *widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				Widget *AddWidget
				(
					Widget *widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				template <typename W, typename... Args>
				std::shared_ptr<W> AddWidget(const std::shared_ptr<W> &widget, Args&&... args);

				template <typename W, typename... Args>
				void AddWidget(std::unique_ptr<W> &&widget, Args&&... args);

				template <typename W, typename... Args>
				std::unique_ptr<W> &&AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args);

				virtual void RemoveWidget(Widget *widget) override;
				void RemoveWidget(size_t index);
				using BaseContainer::RemoveWidget;

				Widget *GetWidgetByIndex(size_t index) const;

				size_t GetIndexOfWidget(Widget *widget) const;
				void SetIndexOfWidget(Widget *widget, size_t index);

				void SetWidgetAlignment(Widget *widget, const Flow::ContentAlignment &alignment);

				AlongSizeMode GetWidgetAlongSizeMode(Widget *widget) const;
				void SetWidgetAlongSizeMode(Widget *widget, AlongSizeMode alongSizeMode);

				AcrossSizeMode GetWidgetAcrossSizeMode(Widget *widget) const;
				void SetWidgetAcrossSizeMode(Widget *widget, AcrossSizeMode acrossSizeMode);

				Flow::ContentDirection GetDirection() const;
				void SetDirection(Flow::ContentDirection direction);
				Flow::ContentLinearPosition GetGravity() const;
				void SetGravity(Flow::ContentLinearPosition gravity);
			protected:
				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			private:
				struct WidgetInfo
				{
					size_t Index;
					Flow::ContentAlignment Alignment;
					AlongSizeMode AlongSizeMode;
					AcrossSizeMode AcrossSizeMode;
					boost::qvm::vec<Geometry::Length, 3> ReleasedSize;

					explicit WidgetInfo
					(
						size_t index,
						const Flow::ContentAlignment &alignment,
						enum AlongSizeMode alongSizeMode,
						enum AcrossSizeMode acrossSizeMode
					);
				};

				std::unordered_map<Widget*, WidgetInfo> mWidgetInfos;

				// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
				std::vector<Widget*> mWidgetsIndexed;

				Flow::ContentDirection mDirection;
				Flow::ContentLinearPosition mGravity;

				void AddWidgetImpl(Widget *widget, const Flow::ContentAlignment &alignment);
				void AddWidgetImpl(Widget *widget, size_t index, const Flow::ContentAlignment &alignment);
				void AddWidgetImpl(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode);

				void AddWidgetImpl
				(
					Widget *widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				void AddWidgetImpl
				(
					Widget *widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
				virtual void HandleWidgetReleased(Widget *widget) override;

				void UpdatePlacement();

				void UpdatePhysicalDirection();
				void UpdateWidgetReleasedSize(Widget *widget, const Geometry::Size &widgetSize);
				void UpdateAlongMaximizedWidgets();
				void UpdateSizeSpecs();
				void UpdateWidgetRules(Widget *widget);
				void UpdateWidgetSize(Widget *widget);
		};

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget(Widget *widget)
		{
			return AddWidget(widget, Flow::ContentAlignment::Center);
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget(Widget *widget, size_t index)
		{
			return AddWidget(widget, index, Flow::ContentAlignment::Center);
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget(Widget *widget, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, alignment);
			return widget;
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget(Widget *widget, size_t index, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, index, alignment);
			return widget;
		}

		template <typename BaseContainer>
		Widget *LinearContainer<BaseContainer>::AddWidget(Widget *widget, AlongSizeMode alongSizeMode, AcrossSizeMode acrossSizeMode)
		{
			AddWidgetImpl(widget, alongSizeMode, acrossSizeMode);
			return widget;
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget
		(
			Widget *widget,
			AlongSizeMode alongSizeMode
		)
		{
			return AddWidget(widget, alongSizeMode, AcrossSizeMode::Max);
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget
		(
			Widget *widget,
			AcrossSizeMode acrossSizeMode
		)
		{
			return AddWidget(widget, AlongSizeMode::Preferred, acrossSizeMode);
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget
		(
			Widget *widget,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, alignment, alongSizeMode, acrossSizeMode);
			return widget;
		}

		template <typename BaseContainer>
		inline Widget *LinearContainer<BaseContainer>::AddWidget
		(
			Widget *widget,
			size_t index,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, index, alignment, alongSizeMode, acrossSizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline std::shared_ptr<W> LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			return BaseContainer::AddChild(widget);
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline void LinearContainer<BaseContainer>::AddWidget(std::unique_ptr<W> &&widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			BaseContainer::AddChild(std::move(widget));
		}

		template <typename BaseContainer>
		template <typename W, typename... Args>
		inline std::unique_ptr<W> &&LinearContainer<BaseContainer>::AddWidgetUnowned(std::unique_ptr<W> &&widget, Args&&... args)
		{
			AddWidget(widget.get(), std::forward<Args>(args)...);
			return BaseContainer::AddChildUnowned(std::move(widget));
		}
	}
}

#endif
