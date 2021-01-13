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
#include "Unicorn/Sdk/Simulator/Mockups/RlPointTrackingService.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Station.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/MediaControl/Player.hpp"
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
	//! \brief Base class of practical Viewers in the Simulator.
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
			std::shared_ptr<Mockups::RlPointTrackingService> GetRlPointTrackingService();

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

			std::shared_ptr<Mockups::MediaControl::Player> GetPlayer();
			void SetPlayer(std::shared_ptr<Mockups::MediaControl::Player> player);

			template <typename Handler>
			boost::signals2::connection AddPlayerChangedHandler(Handler &&handler);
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
			struct PrimaryCaretInfo
			{
				Xr::Widgets::TextCaret *Caret;
				boost::signals2::scoped_connection RootChangedConnection;
				boost::signals2::scoped_connection RemovedConnection;

				PrimaryCaretInfo
				(
					Xr::Widgets::TextCaret *caret,
					boost::signals2::scoped_connection rootChangedConnection, boost::signals2::scoped_connection removedConnection
				);
			};

			std::shared_ptr<Xr::Layers::RlLayer> mRlLayer;
			std::shared_ptr<Mockups::RlPointTrackingService> mRlPointTracking;

			std::shared_ptr<Xr::Layers::WrapperLayer> mVrLayerSlot;
			std::unique_ptr<Xr::Widgets::Containers::FilledContainer> mVrActivityWindowStubContainer;
			std::unique_ptr<Mockups::VrActivityWindowStubWindow> mVrActivityWindowStub;

			std::unordered_map<Xr::Widgets::TextCaret *, PrimaryCaretInfo> mPrimaryCaretInfos;
			Aux::Input::OutSignal<std::shared_ptr<const Xr::Widgets::TextCaret>> *mPrimaryCaretCreated;

			std::shared_ptr<Mockups::MediaControl::Player> mPlayer;

			boost::signals2::signal
			<
				void (const std::shared_ptr<Mockups::MediaControl::Player> &, const std::shared_ptr<Mockups::MediaControl::Player> &)
			>
			mPlayerChanged;
			
			void RemovePrimaryCaret(Xr::Widgets::TextCaret *caret);
	};

	template <typename Handler>
	inline boost::signals2::connection SimulatorViewer::AddPlayerChangedHandler(Handler &&handler)
	{
		return mPlayerChanged.connect(std::forward<Handler>(handler));
	}
}

#include "Unicorn/Sdk/Simulator/Mockups/VrActivity.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrActivityWindowStubWindow.hpp"

#endif
