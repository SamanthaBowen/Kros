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

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Compartment;
	class Widget;

	namespace Containers
	{
	namespace detail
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

				template <typename W>
				W &&AddWidget(W &&widget);

				template <typename W>
				W &&AddWidget(W &&widget, size_t index);

				template <typename W>
				W &&AddWidget(W &&widget, const Flow::ContentAlignment &alignment);

				template <typename W>
				W &&AddWidget(W &&widget, size_t index, const Flow::ContentAlignment &alignment);

				template <typename W>
				W &&AddWidget
				(
					W &&widget,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				template <typename W>
				W &&AddWidget
				(
					W &&widget,
					AlongSizeMode alongSizeMode
				);

				template <typename W>
				W &&AddWidget
				(
					W &&widget,
					AcrossSizeMode acrossSizeMode
				);

				template <typename W>
				W &&AddWidget
				(
					W &&widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				template <typename W>
				W &&AddWidget
				(
					W &&widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				void RemoveWidget(Widget *widget);
				void RemoveWidget(const std::shared_ptr<Widget> &widget);
				void RemoveWidget(size_t index);

				std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;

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

				void AddWidgetImpl(Widget *widget);
				void AddWidgetImpl(Widget *widget, size_t index);
				void AddWidgetImpl(Widget *widget, const Flow::ContentAlignment &alignment);
				void AddWidgetImpl(Widget *widget, size_t index, const Flow::ContentAlignment &alignment);

				void AddWidgetImpl
				(
					Widget *widget,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				void AddWidgetImpl
				(
					Widget *widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				void AddWidgetImpl
				(
					Widget *widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				virtual void HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(Widget *widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
				virtual void HandleWidgetReleased(Widget *widget) override;

				void UpdatePlacement();

				void UpdatePhysicalDirection();
				void UpdateWidgetReleasedSize(const std::shared_ptr<Widget> &widget, const Geometry::Size &widgetSize);
				void UpdateAlongMaximizedWidgets();
				void UpdateSizeSpecs();
				void UpdateWidgetRules(const std::shared_ptr<Widget> &widget);
				void UpdateWidgetSize(const std::shared_ptr<Widget> &widget);
		};

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget(W &&widget)
		{
			AddWidgetImpl(widget);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget(W &&widget, size_t index)
		{
			AddWidgetImpl(widget, index);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget(W &&widget, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, alignment);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget(W &&widget, size_t index, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, index, alignment);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget
		(
			W &&widget,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, alongSizeMode, acrossSizeMode);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget
		(
			W &&widget,
			AlongSizeMode alongSizeMode
		)
		{
			return AddWidget(widget, alongSizeMode, AcrossSizeMode::Max);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget
		(
			W &&widget,
			AcrossSizeMode acrossSizeMode
		)
		{
			return AddWidget(widget, AlongSizeMode::Preferred, acrossSizeMode);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget
		(
			W &&widget,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, alignment, alongSizeMode, acrossSizeMode);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		template <typename W>
		W &&LinearContainer<BaseContainer>::AddWidget
		(
			W &&widget,
			size_t index,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, index, alignment, alongSizeMode, acrossSizeMode);
			return std::forward<W>(widget);
		}

		template <typename BaseContainer>
		inline void LinearContainer<BaseContainer>::RemoveWidget(const std::shared_ptr<Widget> &widget)
		{
			RemoveWidget(widget.get());
		}
	}
	}
}
}
}

#endif
