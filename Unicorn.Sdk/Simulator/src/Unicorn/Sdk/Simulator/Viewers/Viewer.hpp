#ifndef Unicorn_Sdk_Simulator_Viewer_hpp
#define Unicorn_Sdk_Simulator_Viewer_hpp

#include <Unicorn/Xr/Viewer.hpp>

namespace Unicorn::Sdk::Simulator::Viewers
{
	class Viewer :
		public Xr::Viewer
	{
		public:
			Viewer();
			Viewer(const Utils::Text::utf8 &name);
		protected:
			using Xr::Entity::GetSceneNode;
	};

	inline Viewer::Viewer() :
		Viewers::Viewer("Simulator Viewer")
	{
	}

	inline Viewer::Viewer(const Utils::Text::utf8 &name) :
		Xr::Viewer(name)
	{
	}
}

#endif
