#ifndef Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_LinearContainer_hpp

#include <memory>
#include <unordered_map>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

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
				LinearContainer(const Utils::Text::utf8 &name, Flow::ContentDirection direction = Flow::ContentDirection::NextLine);
				virtual ~LinearContainer();

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, bool expand = false);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index, bool expand);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, const Flow::ContentAlignment &alignment, bool expand = false);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, size_t index, const Flow::ContentAlignment &alignment, bool expand = false);

				void RemoveWidget(const std::shared_ptr<Widget> &widget);
				void RemoveWidget(size_t index);

				std::shared_ptr<Widget> GetWidgetByIndex(size_t index) const;
				size_t GetIndexOfWidget(const std::shared_ptr<Widget> &widget) const;
				void SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index);
				void SetWidgetExpand(const std::shared_ptr<Widget> &widget, bool expand);
				void SetWidgetAlignment(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment);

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
					bool Expand;

					explicit WidgetInfo(size_t index, const Flow::ContentAlignment &alignment, bool expand);
				};

				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mInfosByWidget;

				// No container is good for arbitrary inserts, so might as well get blazing fast traversal.
				std::vector<std::shared_ptr<Widget>> mWidgetsIndexed;

				Flow::ContentDirection mDirection;
				Flow::ContentLinearPosition mGravity;

				// HACK: To prevent reentrance in UpdateLayout.
				bool mAlteringLayout;

				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, bool expand);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index, bool expand);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, const Flow::ContentAlignment &alignment, bool expand);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index, const Flow::ContentAlignment &alignment, bool expand);

				virtual boost::qvm::vec<bool, 3> GetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget) const override;

				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;

				virtual void HandleCompartmentMoved(const std::shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose) override;
				virtual void HandleCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

				void UpdateLayout();
				void UpdatePlacement();
		};

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, bool expand)
		{
			AddWidgetImpl(widget, expand);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, size_t index)
		{
			AddWidgetImpl(widget, index, false);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, size_t index, bool expand)
		{
			AddWidgetImpl(widget, index, expand);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, const Flow::ContentAlignment &alignment, bool expand)
		{
			AddWidgetImpl(widget, alignment, expand);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, size_t index, const Flow::ContentAlignment &alignment, bool expand)
		{
			AddWidgetImpl(widget, index, alignment, expand);
			return widget;
		}
	}
	}
}
}
}

#endif
