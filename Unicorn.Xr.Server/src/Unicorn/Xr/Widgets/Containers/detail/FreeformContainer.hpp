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

				void AddWidget(const std::shared_ptr<Widget> &widget, bool keepBox = false);
				void AddWidget(const std::shared_ptr<Widget> &widget, const Geometry::Box &box);
				void RemoveWidget(const std::shared_ptr<Widget> &widget);
			protected:
				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
			private:
				virtual void UpdateCompartment(const std::shared_ptr<Widget> &widget, const std::shared_ptr<Compartment> &compartment) override;
				virtual void HandleCompartmentReleased(const std::shared_ptr<Widget> &widget) override;

				void UpdatePreferredSize();
		};
	}
	}
}
}
}

#endif
