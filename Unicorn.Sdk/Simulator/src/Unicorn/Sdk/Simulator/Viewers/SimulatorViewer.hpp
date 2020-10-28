#ifndef Unicorn_Sdk_Simulator_SimulatorViewer_hpp
#define Unicorn_Sdk_Simulator_SimulatorViewer_hpp

#include <unordered_map>

#include <opencv2/objdetect.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Aux/Input/InputMethod.hpp>
#include <Unicorn/Aux/Input/MultiInputMethod.hpp>

#include <Unicorn/Xr/Viewer.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Geometry/Space.hpp>
#include <Unicorn/Xr/Layers/RlLayer.hpp>
#include <Unicorn/Xr/Layers/WrapperLayer.hpp>
#include <Unicorn/Xr/Tests/TestRay.hpp>
#include <Unicorn/Xr/Widgets/Containers/FilledContainer.hpp>

#include "Unicorn/Sdk/Simulator/RlCameraSet.hpp"
#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Station.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

#include <Unicorn/Xr/Input/OisKeyboard.hpp>

namespace Unicorn::Sdk::Simulator
{
	class Cursor;

	namespace Mockups
	{
		class VrActivity;
		class VrActivityWindowStubWindow;
	}
}

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer :
		public Xr::Viewer
	{
		public:
			using Frequency = boost::units::quantity<boost::units::si::frequency>;
			using Duration = boost::units::quantity<boost::units::si::time>;

			SimulatorViewer(Xr::Geolocation::Earth *earth, std::optional<RlCameraSet> &&rlCameraSet);
			SimulatorViewer(const Utils::Text::utf8 &name, Xr::Geolocation::Earth *earth, std::optional<RlCameraSet> &&rlCameraSet);

			virtual ~SimulatorViewer();

			virtual Xr::Geometry::Space GetStageSpace() const override;

			std::shared_ptr<Xr::Layers::RlLayer> GetRlLayer() const;
			virtual Mockups::Station *GetStation();
			virtual Mockups::Orbiting::Orbit *GetStationOrbit();

			// TODO: Replace with Aux.Input system.
			virtual const Xr::Input::Skeletons::Skeleton *GetSkeleton() const;

			virtual Frequency GetArPossibleFramerate() = 0;
			virtual Frequency GetArActualFramerate() = 0;
			virtual Duration GetArLatency() = 0;

			void SetVrFullspaceActivity(Mockups::VrActivity *vrActivity);

			virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
			(
				Xr::Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
			) override;

			std::shared_ptr<Aux::Geolocation::Measurer> GetGeolocationMeasurer();

			void AddTextInputMethod(std::shared_ptr<Aux::Input::InputMethod> inputMethod);
		protected:
			static
			std::unique_ptr<Controllers::RemoteSkeletonController>
			CreateSkeletonController
			(const Controllers::RemoteSkeletonAuthority &remoteSkeletonAuthority);

			using Xr::Entity::GetSceneNode;

			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
			std::shared_ptr<Xr::Input::OisKeyboard> mKeyboard;
			std::shared_ptr<Aux::Input::MultiInputMethod> mTextInputMethod;

			void UpdateRlTracking();

			bool GetHasFullspaceVrActivity() const;
			bool GetIsVrActivityWindowStubPresented() const;
			void SetIsVrActivityWindowStubPresented(bool isPresented);
		private:
			struct PrimaryCaretInfo;

			std::shared_ptr<Xr::Layers::RlLayer> mRlLayer;
			std::unique_ptr<Aux::Media::InStream> mRlVideoStream;
			int mRlTrackingSkipFramesLeft;
			cv::QRCodeDetector mRlQrCodeDetector;
			std::shared_ptr<RlPoint> mRlPoint;
			std::unique_ptr<Mockups::RlMarker> mRlMarker;
			Xr::Widgets::Features::Label *mRlMarkerLabel;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Geometry::Ray>> mRlRays;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::optional<Utils::Text::utf8>> mRlTexts;
			std::unordered_map<Aux::Media::Video::StereoChannel, std::unique_ptr<Xr::Tests::TestRay>> mRlTestRays;

			std::shared_ptr<Xr::Layers::WrapperLayer> mVrLayerSlot;
			std::unique_ptr<Xr::Widgets::Containers::FilledContainer> mVrActivityWindowStubContainer;
			std::unique_ptr<Mockups::VrActivityWindowStubWindow> mVrActivityWindowStub;

			std::unordered_map<Xr::Widgets::TextCaret *, PrimaryCaretInfo> mPrimaryCaretInfos;
			Aux::Input::OutSignal<std::shared_ptr<const Xr::Widgets::TextCaret>> *mPrimaryCaretCreated;
			
			void RemovePrimaryCaret(Xr::Widgets::TextCaret *caret);
	};
}

#include "Unicorn/Sdk/Simulator/Mockups/VrActivity.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrActivityWindowStubWindow.hpp"

#endif
