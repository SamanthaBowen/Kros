#ifndef Unicorn_Xr_Widgets_Containers_SpaceContainer_hpp
#define Unicorn_Xr_Widgets_Containers_SpaceContainer_hpp

#include "Container.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	class SpaceContainer :
		public Container
	{
		public:
			SpaceContainer(const Utils::Text::utf8 &name);
			virtual ~SpaceContainer() = default;
		protected:
			void Constrict(Geometry::Box &box) const;
		private:
			virtual std::unique_ptr<Compartment> CreateCompartment(Widget *widget) const override;
	};

	inline void SpaceContainer::Constrict(Geometry::Box &box) const
	{
	}
}

#endif
