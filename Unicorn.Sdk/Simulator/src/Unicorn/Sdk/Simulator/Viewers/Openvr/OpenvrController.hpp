#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Aux/Input/Path.hpp>

#include <Unicorn/Xr/Handedness.hpp>
#include <Unicorn/Xr/Sources/Source.hpp>
#include <Unicorn/Xr/Widgets/RulerEdge.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "OpenvrTrackedEntity.hpp"

namespace vr
{
	struct VREvent_Controller_t;
	struct VRControllerState001_t;
}

namespace Unicorn::Xr
{
	namespace detail::Parts
	{
		class Cube;
	}

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
		class AbsolutePush;
	}

	namespace Widgets
	{
		class RulerEnd;
	}
}

namespace Unicorn::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrRenderModel;

	class OpenvrController :
		public OpenvrTrackedEntity
	{
		friend class Viewers::OpenvrViewer;
		friend class Openvr::OpenvrRenderModel;

		public:
			// TODO: Move some of this to Unicorn.Aux.Input.
			template <typename T = void>
			class Component;

			Xr::Handedness GetHandedness();

			Xr::Widgets::Features::Label *GetDebugLabel();
		protected:
			OpenvrController(OpenvrViewer *viewer, uint32_t index);
		private:
			class ComponentValues;

			std::unique_ptr<ComponentValues> mComponentValues;

			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
			std::unique_ptr<Xr::Widgets::Features::Label> mDebugLabel;
			std::unique_ptr<Xr::Widgets::Features::Label> mStatusLabel;

			std::unique_ptr<Xr::Widgets::RulerEdge> mRulerEdge;
			Xr::Widgets::RulerEnd *mRulerEnd0;
			Xr::Widgets::RulerEnd *mRulerEnd1;

			std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;
			std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrab;

			virtual void Update() override;
			void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
	};

	template <>
	class OpenvrController::Component<void>
	{
		public:
			const Unicorn::Utils::Id Id;

			inline Component(Unicorn::Utils::Id &&id) :
				Id(std::move(id))
			{
			}

			inline bool operator==(const Component &rhs) const
			{
				return Id == rhs.Id;
			}

			inline size_t hash_code() const
			{
				return Id.hash_code();
			}
	};

	template <typename T>
	class OpenvrController::Component :
		public Component<void>
	{
		public:
			inline Component(Unicorn::Utils::Id &&id) :
				Component<void>(std::move(id))
			{
			}
	};

	inline Xr::Widgets::Features::Label *OpenvrController::GetDebugLabel()
	{
		return mDebugLabel.get();
	}
}

namespace std
{
	template <typename T>
	struct hash<Unicorn::Sdk::Simulator::Viewers::Openvr::OpenvrController::Component<T>>
	{
		size_t operator()(const Unicorn::Sdk::Simulator::Viewers::Openvr::OpenvrController::Component<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

namespace Unicorn::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrController::ComponentValues
	{
		private:
			std::unordered_map<Component<void>, std::shared_ptr<void>> mSources;

			void FillSources();

			template <typename T0, typename... TRemaining>
			void FillSources(const Component<T0> &c0, const Component<TRemaining> &... cr);
		public:
			template <typename... Ts>
			ComponentValues(const Component<Ts> &... components);

			template <typename T>
			std::shared_ptr<Unicorn::Xr::Sources::Source<T>> GetSource(const Component<T> &component);

			// TODO: ReadonlySource that wraps another source.
			// TODO: template <typename T>
			// TODO: std::shared_ptr<Source<T>> GetSource(const Component<T> &component) const;
	};
}

#endif
