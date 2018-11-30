#ifndef Unicorn_Sdk_Simulator_Viewers_CalibrationTool_hpp
#define Unicorn_Sdk_Simulator_Viewers_CalibrationTool_hpp

#include <OgreViewport.h>

#include <Unicorn/Xr/Viewer.hpp>

#include "ArCameraSet.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class CalibrationTool :
		public Xr::Viewer
	{
		public:
			CalibrationTool
			(
				Ogre::RenderWindow *window,
				std::unique_ptr<ArCameraSet> arCameraSet
			);

			virtual ~CalibrationTool() = default;

			virtual void Update() override;
			virtual double GetAverageFps() override; // TODO: Should be Framerate : frequency, not Fps : raw float.

			virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
			(
				Xr::Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
			) override;
		private:
			std::unique_ptr<ArCameraSet> mArCameraSet;

			Ogre::RenderWindow *mWindow;
			Ogre::Camera *mCamera;
			std::unique_ptr<Ogre::Viewport> mViewportLeft;
			std::unique_ptr<Ogre::Viewport> mViewportRight;
	};
}

#endif
