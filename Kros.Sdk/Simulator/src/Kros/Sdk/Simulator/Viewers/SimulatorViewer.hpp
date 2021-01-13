#ifndef Kros_Sdk_Simulator_SimulatorViewer_hpp
#define Kros_Sdk_Simulator_SimulatorViewer_hpp

#include <unordered_map>

#include <opencv2/objdetect.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include <Kros/Aux/Geolocation/Measurer.hpp>
#include <Kros/Aux/Input/InputMethod.hpp>
#include <Kros/Aux/Input/MultiInputMethod.hpp>

#include <Kros/XrUi/Viewer.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>
#include <Kros/XrUi/Geometry/Space.hpp>
#include <Kros/XrUi/Layers/RlLayer.hpp>
#include <Kros/XrUi/Layers/WrapperLayer.hpp>
#include <Kros/XrUi/Tests/TestRay.hpp>
#include <Kros/XrUi/Widgets/Containers/FilledContainer.hpp>

#include "Kros/Sdk/Simulator/RlCameraSet.hpp"
#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "Kros/Sdk/Simulator/Mockups/RlPointTrackingService.hpp"
#include "Kros/Sdk/Simulator/Mockups/Station.hpp"
#include "Kros/Sdk/Simulator/Mockups/MediaControl/Player.hpp"
#include "Kros/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

#include <Kros/XrUi/Input/OisKeyboard.hpp>

namespace Kros::Sdk::Simulator
{
	class Cursor;

	namespace Mockups
	{
		class VrActivity;
		class VrActivityWindowStubWindow;
	}
}

namespace Kros::Sdk::Simulator::Viewers
{
	//! \brief Base class of practical Viewers in the Simulator.
	class SimulatorViewer :
		public XrUi::Viewer
	{
		public:
			using Frequency = boost::units::quantity<boost::units::si::frequency>;
			using Duration = boost::units::quantity<boost::units::si::time>;

			SimulatorViewer(XrUi::Geolocation::Earth *earth, std::optional<RlCameraSet> &&rlCameraSet);
			SimulatorViewer(const Utils::Text::utf8 &name, XrUi::Geolocation::Earth *earth, std::optional<RlCameraSet> &&rlCameraSet);

			virtual ~SimulatorViewer();

			virtual XrUi::Geometry::Space GetStageSpace() const override;

			std::shared_ptr<XrUi::Layers::RlLayer> GetRlLayer() const;
			virtual Mockups::Station *GetStation();
			virtual Mockups::Orbiting::Orbit *GetStationOrbit();
			std::shared_ptr<Mockups::RlPointTrackingService> GetRlPointTrackingService();

			// TODO: Replace with Aux.Input system.
			virtual const XrUi::Input::Skeletons::Skeleton *GetSkeleton() const;

			virtual Frequency GetArPossibleFramerate() = 0;
			virtual Frequency GetArActualFramerate() = 0;
			virtual Duration GetArLatency() = 0;

			void SetVrFullspaceActivity(Mockups::VrActivity *vrActivity);

			virtual std::shared_ptr<XrUi::Widgets::TextCaret> ConsiderCaret
			(
				XrUi::Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<XrUi::Geometry::Length, 3> &relativePosition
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

			using XrUi::Entity::GetSceneNode;

			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
			std::shared_ptr<XrUi::Input::OisKeyboard> mKeyboard;
			std::shared_ptr<Aux::Input::MultiInputMethod> mTextInputMethod;

			void UpdateRlTracking();

			bool GetHasFullspaceVrActivity() const;
			bool GetIsVrActivityWindowStubPresented() const;
			void SetIsVrActivityWindowStubPresented(bool isPresented);
		private:
			struct PrimaryCaretInfo
			{
				XrUi::Widgets::TextCaret *Caret;
				boost::signals2::scoped_connection RootChangedConnection;
				boost::signals2::scoped_connection RemovedConnection;

				PrimaryCaretInfo
				(
					XrUi::Widgets::TextCaret *caret,
					boost::signals2::scoped_connection rootChangedConnection, boost::signals2::scoped_connection removedConnection
				);
			};

			std::shared_ptr<XrUi::Layers::RlLayer> mRlLayer;
			std::shared_ptr<Mockups::RlPointTrackingService> mRlPointTracking;

			std::shared_ptr<XrUi::Layers::WrapperLayer> mVrLayerSlot;
			std::unique_ptr<XrUi::Widgets::Containers::FilledContainer> mVrActivityWindowStubContainer;
			std::unique_ptr<Mockups::VrActivityWindowStubWindow> mVrActivityWindowStub;

			std::unordered_map<XrUi::Widgets::TextCaret *, PrimaryCaretInfo> mPrimaryCaretInfos;
			Aux::Input::OutSignal<std::shared_ptr<const XrUi::Widgets::TextCaret>> *mPrimaryCaretCreated;

			std::shared_ptr<Mockups::MediaControl::Player> mPlayer;

			boost::signals2::signal
			<
				void (const std::shared_ptr<Mockups::MediaControl::Player> &, const std::shared_ptr<Mockups::MediaControl::Player> &)
			>
			mPlayerChanged;
			
			void RemovePrimaryCaret(XrUi::Widgets::TextCaret *caret);
	};

	template <typename Handler>
	inline boost::signals2::connection SimulatorViewer::AddPlayerChangedHandler(Handler &&handler)
	{
		return mPlayerChanged.connect(std::forward<Handler>(handler));
	}
}

#include "Kros/Sdk/Simulator/Mockups/VrActivity.hpp"
#include "Kros/Sdk/Simulator/Mockups/VrActivityWindowStubWindow.hpp"

#endif
