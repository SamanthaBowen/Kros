#ifndef Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp
#define Unicorn_Xr_Widgets_Containers_detail_FreeformContainer_hpp

#include <memory>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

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
				FreeformContainer(const Utils::Text::utf8 &name);
				virtual ~FreeformContainer();

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, bool keepBox = false);

				template <typename W>
				const std::shared_ptr<W> &AddWidget(const std::shared_ptr<W> &widget, const Geometry::Box &box);

				void RemoveWidget(const std::shared_ptr<Widget> &widget);
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			private:
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, bool keepBox);
				void AddWidgetImpl(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);

				virtual boost::qvm::vec<bool, 3> GetWidgetProgrammerResizableDimensions(const std::shared_ptr<Widget> &widget) const override;

				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;

				virtual void HandleCompartmentResized(const std::shared_ptr<Widget> &widget, const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

				void ConstrainWidget(const std::shared_ptr<Widget> &widget);
				void UpdateSizeSpecs();
		};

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
