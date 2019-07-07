#ifndef Unicorn_Xr_Widgets_Containers_Panel_hpp
#define Unicorn_Xr_Widgets_Containers_Panel_hpp

#include "Container.hpp"

namespace Unicorn::Xr::Widgets::Containers
{
	// TODO: Rename to PanelContainer or PlaneContainer.
	class Panel :
		public Container
	{
		public:
			Panel(const Utils::Text::utf8 &name);
			virtual ~Panel() = default;
		protected:
			void Constrict(Geometry::Box &box) const;
		private:
			virtual std::unique_ptr<Compartment> CreateCompartment(Widget *widget) const override;
	};

	inline void Panel::Constrict(Geometry::Box &box) const
	{
		const auto containerDepthHalf = Z(GetSize())/2;

		X(box.Pose.Orientation) = 0;
		Y(box.Pose.Orientation) = 0;

		if (mag(box.Pose.Orientation) == 0)
			box.Pose.Orientation = boost::qvm::identity_quat<double>();
		else
			normalize(box.Pose.Orientation);

		Z(box.Pose.Position) = -containerDepthHalf + Z(box.Size)/2;
	}
}

#endif
