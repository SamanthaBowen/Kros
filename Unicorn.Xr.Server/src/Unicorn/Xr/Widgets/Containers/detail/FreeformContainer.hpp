#ifndef Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp

#include <memory>
#include <unordered_map>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/SizeSpecs.hpp"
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
		class FreeformContainer :
			public BaseContainer
		{
			public:
				enum class SizeMode
				{
					Preferred,
					Manual
				};

				FreeformContainer(const Utils::Text::utf8 &name);
				virtual ~FreeformContainer();

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, bool keepBox = false);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, const Geometry::Box &box);

				void RemoveWidget(const std::shared_ptr<Widget> &widget);

				SizeMode GetWidgetSizeMode(const std::shared_ptr<Widget> &widget) const;
				void SetWidgetSizeMode(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			private:
				struct WidgetInfo
				{
					SizeMode SizeMode;

					explicit WidgetInfo(enum SizeMode sizeMode);
				};

				std::unordered_map<std::shared_ptr<Widget>, WidgetInfo> mWidgetInfos;

				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode sizeMode);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, bool keepBox);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);

				virtual void HandleWidgetSizeSpecsChanged(const std::shared_ptr<Widget> &widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs) override;
				virtual void HandleWidgetIsAutoSizedChanged(const std::shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized) override;
				virtual void HandleWidgetMovedOrResized(const std::shared_ptr<Widget> &widget, const Geometry::Box &oldArragementBox, const Geometry::Box &newArrangementBox) override;
				virtual void HandleWidgetReleased(const std::shared_ptr<Widget> &widget) override;

				void ConstrainWidget(const std::shared_ptr<Widget> &widget);
				void UpdateSizeSpecs();
				void UpdateWidgetRules(const std::shared_ptr<Widget> &widget);
				void UpdateWidgetSize(const std::shared_ptr<Widget> &widget);
		};

		template <typename BaseContainer>
		inline FreeformContainer<BaseContainer>::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
			SizeMode(sizeMode)
		{
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, SizeMode sizeMode)
		{
			AddWidgetImpl(widget, sizeMode);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, bool keepBox)
		{
			AddWidgetImpl(widget, keepBox);
			return widget;
		}

		template <typename BaseContainer>
		template <typename W>
		const std::shared_ptr<W> &FreeformContainer<BaseContainer>::AddWidget(const std::shared_ptr<W> &widget, const Geometry::Box &box)
		{
			AddWidgetImpl(widget, box);
			return widget;
		}
	}
	}
}
}
}

#endif
