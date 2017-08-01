#ifndef Unicorn_Xr_Widgets_Containers_Panel_hpp
#define Unicorn_Xr_Widgets_Containers_Panel_hpp

#include "Container.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
	class Panel :
		public Container
	{
		public:
			Panel(const Utils::Text::utf8 &name);

			bool GetIsAutoSizedDepth() const;
			void SetIsAutoSizedDepth(bool autoSizedDepth);
		protected:
			void Constrict(Geometry::Box &box) const;
		private:
			virtual std::shared_ptr<Compartment> CreateCompartment(const std::shared_ptr<Widget> &widget) const override;
	};

	inline void Panel::Constrict(Geometry::Box &box) const
	{
		double containerDepthHalf = Z(GetSize())/2;

		X(box.Pose.Orientation) = 0;
		Y(box.Pose.Orientation) = 0;

		if (mag(box.Pose.Orientation) == 0)
			box.Pose.Orientation = boost::qvm::identity_quat<double>();
		else
			normalize(box.Pose.Orientation);

		Z(box.Pose.Position) = -containerDepthHalf + Z(box.Size)/2;
	}
}
}
}
}

#endif
