#ifndef Unicorn_Xr_Viewers_Viewer_hpp
#define Unicorn_Xr_Viewers_Viewer_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn::Xr
{
	namespace Widgets
	{
		class TextCaret;

		namespace Features
		{
			class TextFeatureBase;

			template <typename Text>
			class TextFeature;
		}
	}

	class Viewer :
		public Entity
	{
		template <typename Text>
		friend class Widgets::Features::TextFeature;

		public:
			Viewer();
			Viewer(const Utils::Text::utf8 &name);

			virtual ~Viewer();

			virtual void Update() = 0;
			void LookAt(const boost::qvm::vec<Geometry::Length, 3> &absoluteTarget);
		protected:
			virtual std::shared_ptr<Widgets::TextCaret> ConsiderCaret
			(
				Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Pose::Length, 3> &relativePosition
			) = 0;
	};
}

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

#endif
