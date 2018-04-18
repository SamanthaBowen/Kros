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
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, const Flow::ContentAlignment &alignment);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index, const Flow::ContentAlignment &alignment);

				template <typename W>
				const std::shared_ptr<W> &AddWidget
				(
					const std::shared_ptr<W> &widget,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				template <typename W>
				const std::shared_ptr<W> &AddWidget
				(
					const std::shared_ptr<W> &widget,
					AlongSizeMode alongSizeMode
				);

				template <typename W>
				const std::shared_ptr<W> &AddWidget
				(
					const std::shared_ptr<W> &widget,
					AcrossSizeMode acrossSizeMode
				);

				template <typename W>
				const std::shared_ptr<W> &AddWidget
				(
					const std::shared_ptr<W> &widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				template <typename W>
				const std::shared_ptr<W> &AddWidget
				(
					const std::shared_ptr<W> &widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode = AcrossSizeMode::Max
				);

				void RemoveWidget(const std::shared_ptr<Widget> &widget);
				void RemoveWidget(size_t index);

				std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;

				size_t GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const;
				void SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index);

				void SetWidgetAlignment(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment);

				AlongSizeMode GetWidgetAlongSizeMode(const std::shared_ptr<Widget> &widget) const;
				void SetWidgetAlongSizeMode(const std::shared_ptr<Widget> &widget, AlongSizeMode alongSizeMode);

				AcrossSizeMode GetWidgetAcrossSizeMode(const std::shared_ptr<Widget> &widget) const;
				void SetWidgetAcrossSizeMode(const std::shared_ptr<Widget> &widget, AcrossSizeMode acrossSizeMode);

				Flow::ContentDirection GetDirection() const;
				void SetDirection(Flow::ContentDirection direction);
				Flow::ContentLinearPosition GetGravity() const;
				void SetGravity(Flow::ContentLinearPosition gravity);
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			private:
				struct WidgetInfo
				{
					size_t Index;
					Flow::ContentAlignment Alignment;
					AlongSizeMode AlongSizeMode;
					AcrossSizeMode AcrossSizeMode;
					boost::qvm::vec<double, 3> ReleasedSize;

					explicit WidgetInfo
					(
						size_t index,
						const Flow::ContentAlignment &alignment,
						enum AlongSizeMode alongSizeMode,
						enum AcrossSizeMode acrossSizeMode
					);
				};

				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mWidgetInfos;

				// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
				std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;

				Flow::ContentDirection mDirection;
				Flow::ContentLinearPosition mGravity;

				void AddWidgetImpl(const std::shared_ptr<Widget> &widget);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index, const Flow::ContentAlignment &alignment);

				void AddWidgetImpl
				(
					const std::shared_ptr<Widget> &widget,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				void AddWidgetImpl
				(
					const std::shared_ptr<Widget> &widget,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				void AddWidgetImpl
				(
					const std::shared_ptr<Widget> &widget,
					size_t index,
					const Flow::ContentAlignment &alignment,
					AlongSizeMode alongSizeMode,
					AcrossSizeMode acrossSizeMode
				);

				virtual void HandleWidgetSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(const std::shared_ptr<Widget> &widget, const Geometry::Box &oldBox, const Geometry::Box &newBox) override;
				virtual void HandleWidgetReleased(const std::shared_ptr<Widget> &widget) override;

				void UpdatePlacement();

				void UpdatePhysicalDirection();
				void UpdateWidgetReleasedSize(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &widgetSize);
				void UpdateAlongMaximizedWidgets();
				void UpdateSizeSpecs();
				void UpdateWidgetRules(const std::shared_ptr<Widget> &widget);
				void UpdateWidgetSize(const std::shared_ptr<Widget> &widget);
		};

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget)
		{
			AddWidgetImpl(widget);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, size_t index)
		{
			AddWidgetImpl(widget, index);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, alignment);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, size_t index, const Flow::ContentAlignment &alignment)
		{
			AddWidgetImpl(widget, index, alignment);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget
		(
			const std::shared_ptr<W> &widget,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, alongSizeMode, acrossSizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget
		(
			const std::shared_ptr<W> &widget,
			AlongSizeMode alongSizeMode
		)
		{
			return AddWidget(widget, alongSizeMode, AcrossSizeMode::Max);
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget
		(
			const std::shared_ptr<W> &widget,
			AcrossSizeMode acrossSizeMode
		)
		{
			return AddWidget(widget, AlongSizeMode::Preferred, acrossSizeMode);
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget
		(
			const std::shared_ptr<W> &widget,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, alignment, alongSizeMode, acrossSizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget
		(
			const std::shared_ptr<W> &widget,
			size_t index,
			const Flow::ContentAlignment &alignment,
			AlongSizeMode alongSizeMode,
			AcrossSizeMode acrossSizeMode
		)
		{
			AddWidgetImpl(widget, index, alignment, alongSizeMode, acrossSizeMode);
			return widget;
		}
	}
	}
}
}
}

#endif
