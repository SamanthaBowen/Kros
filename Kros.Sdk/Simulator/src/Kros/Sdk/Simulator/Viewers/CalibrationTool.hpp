#ifndef Unicorn_Sdk_Simulator_Viewers_CalibrationTool_hpp
#define Unicorn_Sdk_Simulator_Viewers_CalibrationTool_hpp

#include <OgreViewport.h>

#include <OISEvents.h>
#include <OISInputManager.h>
#include <OISKeyboard.h>

#include <Unicorn/Xr/Viewer.hpp>

#include "ArCameraSet.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	//! \brief Pseudo-Viewer designed to calibrate AR cameras.
	class CalibrationTool :
		public Xr::Viewer, private OIS::KeyListener
	{
		public:
			CalibrationTool
			(
				Ogre::RenderWindow *window,
				OIS::InputManager* inputManager,
				std::unique_ptr<ArCameraSet> arCameraSet
			);

			virtual ~CalibrationTool();

			virtual Xr::Geometry::Space GetStageSpace() const override;

			virtual void Update() override;
			boost::units::quantity<boost::units::si::frequency> GetAverageFramerate();

			virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
			(
				Xr::Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
			) override;
		private:
			enum class State :
				uint8_t
			{
				NotFinding	= 0,
				Finding		= 1,
				Recording	= 1 | 2,
				Testing		= 4,
			};

			friend State operator &(State, State);

			static const cv::Size2i ChessboardPatternSize;
			static const cv::Size2d ChessboardSquareSizeInMeters;
			static const std::vector<cv::Point3f> ChessboardCornersObj;

			static std::vector<cv::Point3f> GenerateChessboardCornersObj();

			State mCurrentState;

			std::unique_ptr<ArCameraSet> mArCameraSet;

			Ogre::RenderWindow *mWindow;
			OIS::InputManager* mInputManager;
			OIS::Keyboard* mKeyboard;

			Ogre::Camera *mCamera;
			std::unique_ptr<Ogre::Viewport> mViewportMono;
			std::unique_ptr<Ogre::Viewport> mViewportLeft;
			std::unique_ptr<Ogre::Viewport> mViewportRight;

			std::unordered_map<ArCamera*, std::optional<std::vector<cv::Point2f>>> mChessboardCorners;
			std::vector<std::vector<cv::Point3f>> mObjectPoints;
			std::vector<std::vector<cv::Point2f>> mImageMonoPoints;
			std::vector<std::vector<cv::Point2f>> mImageLeftPoints;
			std::vector<std::vector<cv::Point2f>> mImageRightPoints;

			void SetCurrentState(State state);

			bool FindChessboard(ArCamera &camera, cv::UMat &in, cv::UMat &out);
			void RecordPoints();
			void CalibrateStereo();

			void CalibrateMono
			(
				ArCamera *camera,
				const std::vector<std::vector<cv::Point2f>> &imagePoints,
				const std::filesystem::path &calibrationFile
			);

			virtual bool keyPressed(const OIS::KeyEvent &arg) override;
			virtual bool keyReleased(const OIS::KeyEvent &arg) override;
	};

	inline CalibrationTool::State operator &(CalibrationTool::State lhs, CalibrationTool::State rhs)
	{
		return CalibrationTool::State(uint8_t(lhs) & uint8_t(rhs));
	}
}

#endif
