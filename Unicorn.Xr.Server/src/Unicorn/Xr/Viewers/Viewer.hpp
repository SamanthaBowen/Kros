#ifndef Unicorn_Xr_Viewers_Viewer_hpp
#define Unicorn_Xr_Viewers_Viewer_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Widgets
	{
		class TextCaret;

		namespace Features
		{
			class TextFeatureBase;
		}
	}

	namespace Viewers
	{
		class Viewer :
			public Entity
		{
			public:
				Viewer();
				Viewer(const Utils::Text::utf8 &name);

				virtual void Update() = 0;
				virtual double GetAverageFps() = 0;

				void LookAt(const boost::qvm::vec<Geometry::Length, 3> &absoluteTarget);

				virtual std::shared_ptr<Widgets::TextCaret> ConsiderCaret
				(
					const std::shared_ptr<Widgets::Features::TextFeatureBase> &target,
					const boost::qvm::vec<Pose::Length, 3> &relativePosition
				) = 0;
		};
	}
}
}

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

#endif
