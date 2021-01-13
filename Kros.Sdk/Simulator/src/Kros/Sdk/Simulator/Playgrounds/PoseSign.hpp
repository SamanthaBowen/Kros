#ifndef Kros_Sdk_Simulator_Playgrounds_PoseSign_hpp
#define Kros_Sdk_Simulator_Playgrounds_PoseSign_hpp

#include <Kros/XrUi/Widgets/Features/Label.hpp>

namespace Kros::XrUi::Tests
{
	class PoseSign :
		public XrUi::Widgets::Features::Label
	{
		public:
			PoseSign(XrUi::Geometry::Space space);
			PoseSign(XrUi::Geometry::Space space, const std::shared_ptr<XrUi::Entity> &trackedEntity);

			~PoseSign();
		private:
			std::shared_ptr<XrUi::Entity> mTrackedEntity;
	};
}

#endif
