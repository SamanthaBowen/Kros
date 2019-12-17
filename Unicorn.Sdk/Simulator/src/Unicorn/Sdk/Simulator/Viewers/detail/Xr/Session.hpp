#ifndef Xr_Session_hpp
#define Xr_Session_hpp

#include <openxr/openxr.h>
#include <GL/glcorearb.h>

#include "ReferenceSpaceFrame.hpp"
#include "SessionCreateInfo.hpp"
#include "SessionBeginInfo.hpp"
#include "ActionsSyncInfo.hpp"
#include "Space.hpp"
#include "Swapchain.hpp"
#include "FrameState.hpp"
#include "FrameWaitInfo.hpp"
#include "FrameBeginInfo.hpp"
#include "FrameEndInfo.hpp"
#include "ViewLocateInfo.hpp"
#include "View.hpp"
#include "ViewState.hpp"

namespace Xr
{
	class Instance;
	
	enum class OpenglImageFormat :
		int64_t
	{
		Rgb8	= GL_RGB8,
		Rgb32f	= GL_RGB32F,
		Rgba8	= GL_RGBA8,
		Rgba32f	= GL_RGBA32F,
	};
	
	class Session
	{
		friend Instance;
		
		public:
			Session(const Session &) = delete;
			
			constexpr Session();
			Session(Session &&other);
			constexpr Session(std::nullptr_t np);
			constexpr explicit Session(XrSession internal);
			
			~Session();
			
			operator XrSession();
			
			Session &operator =(Session &&rhs);
			
			std::vector<ReferenceSpaceFrame> GetReferenceSpaceFrames(Result &result);
			std::vector<ReferenceSpaceFrame> GetReferenceSpaceFrames();
			
			Space GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset, const void *next, Result &result);
			Space GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset, const void *next);
			Space GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset);
			Space GetSpace(ReferenceSpaceFrame origin);
			
			std::vector<int64_t> GetSwapchainFormats(Result &result);
			std::vector<int64_t> GetSwapchainFormats();
			
			// TODO: std::vector<OpenglImageFormat> GetOpenglSwapchainFormats(Result &result);
			// TODO: std::vector<OpenglImageFormat> GetOpenglSwapchainFormats();
			
			Swapchain CreateSwapchain(const SwapchainCreateInfo &createInfo, Result &result);
			Swapchain CreateSwapchain(const SwapchainCreateInfo &createInfo);
			
			void Begin(const SessionBeginInfo &beginInfo, Result &result);
			void Begin(const SessionBeginInfo &beginInfo);
			void Begin(ViewConfigurationType primaryViewConfigurationType, Result &result);
			void Begin(ViewConfigurationType primaryViewConfigurationType);
			void End(Result &result);
			void End();
			
			void SyncActions(const ActionsSyncInfo &info, Result &result);
			void SyncActions(const ActionsSyncInfo &info);
			void SyncActions(std::initializer_list<ActionSubset> actionSubsets);
			
			FrameState WaitFrame(const FrameWaitInfo &info, Result &result);
			FrameState WaitFrame();
			
			void BeginFrame(const FrameBeginInfo &info, Result &result);
			void BeginFrame();
			
			void EndFrame(const FrameEndInfo &info, Result &result);
			void EndFrame(Time displayTime, EnvironmentBlendMode environmentBlendMode, std::vector<std::unique_ptr<CompositionLayer>> layers);
			
			std::vector<View> LocateViews(const ViewLocateInfo &info, ViewState &state, Result &result);
			std::vector<View> LocateViews(ViewConfigurationType viewConfigurationType, Time displayTime, XrSpace space);
		private:
			XrSession mInternal;
			
			Session(XrInstance instance, const SessionCreateInfo &createInfo, Result &result);
	};
	
	inline constexpr Session::Session() :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline Session::Session(Session &&other) :
		mInternal(std::exchange(other.mInternal, XR_NULL_HANDLE))
	{
	}
	
	inline constexpr Session::Session(std::nullptr_t np) :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline constexpr Session::Session(XrSession internal) :
		mInternal(internal)
	{
	}
	
	inline Session::Session(XrInstance instance, const SessionCreateInfo &createInfo, Result &result)
	{
		result = xrCreateSession(instance, &(const XrSessionCreateInfo &)createInfo, &mInternal);
	}
	
	inline Session::~Session()
	{
		if (mInternal)
			xrDestroySession(mInternal);
	}
	
	inline Session::operator XrSession()
	{
		return mInternal;
	}
	
	inline Session &Session::operator =(Session &&rhs)
	{
		std::swap(mInternal, rhs.mInternal);
		return *this;
	}
	
	inline std::vector<ReferenceSpaceFrame> Session::GetReferenceSpaceFrames(Result &result)
	{
		return detail::Enumerate<ReferenceSpaceFrame, XrReferenceSpaceType, xrEnumerateReferenceSpaces>(result, mInternal);
	}
	
	inline std::vector<ReferenceSpaceFrame> Session::GetReferenceSpaceFrames()
	{
		Result result;
		auto referenceSpaceFrames = GetReferenceSpaceFrames(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return referenceSpaceFrames;
	}
	
	inline Space Session::GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset, const void *next, Result &result)
	{
		XrReferenceSpaceCreateInfo createInfo { XR_TYPE_REFERENCE_SPACE_CREATE_INFO, next, origin };
		
		createInfo.poseInReferenceSpace.position.x = X(offset.Position) / boost::units::si::meters;
		createInfo.poseInReferenceSpace.position.y = Y(offset.Position) / boost::units::si::meters;
		createInfo.poseInReferenceSpace.position.z = Z(offset.Position) / boost::units::si::meters;
		
		createInfo.poseInReferenceSpace.orientation.w = S(offset.Orientation);
		createInfo.poseInReferenceSpace.orientation.x = X(offset.Orientation);
		createInfo.poseInReferenceSpace.orientation.y = Y(offset.Orientation);
		createInfo.poseInReferenceSpace.orientation.z = Z(offset.Orientation);
		
		XrSpace space;
		result = xrCreateReferenceSpace(mInternal, &createInfo, &space);
		
		return Space(space);
	}
	
	inline Space Session::GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset, const void *next)
	{
		Result result;
		auto space = GetSpace(origin, offset, next, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return space;
	}
	
	inline Space Session::GetSpace(ReferenceSpaceFrame origin, const Unicorn::Xr::Pose &offset)
	{
		return GetSpace(origin, offset, nullptr);
	}
	
	inline Space Session::GetSpace(ReferenceSpaceFrame origin)
	{
		return GetSpace(origin, Unicorn::Xr::Pose());
	}
	
	inline std::vector<int64_t> Session::GetSwapchainFormats(Result &result)
	{
		return detail::Enumerate<int64_t, int64_t, xrEnumerateSwapchainFormats>(result, mInternal);
	}
	
	inline std::vector<int64_t> Session::GetSwapchainFormats()
	{
		Result result;
		auto swapchainFormats = GetSwapchainFormats(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return swapchainFormats;
	}
	
	inline Swapchain Session::CreateSwapchain(const SwapchainCreateInfo &createInfo, Result &result)
	{
		return Swapchain(*this, createInfo, result);
	}
	
	inline Swapchain Session::CreateSwapchain(const SwapchainCreateInfo &createInfo)
	{
		Result result;
		Swapchain swapchain = CreateSwapchain(createInfo, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return swapchain;
	}
	
	inline void Session::Begin(const SessionBeginInfo &beginInfo, Result &result)
	{
		result = xrBeginSession(mInternal, &(const XrSessionBeginInfo &)(beginInfo));
	}
	
	inline void Session::Begin(const SessionBeginInfo &beginInfo)
	{
		Result result;
		Begin(beginInfo, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline void Session::Begin(ViewConfigurationType primaryViewConfigurationType, Result &result)
	{
		return Begin(SessionBeginInfo(primaryViewConfigurationType), result);
	}
	
	inline void Session::Begin(ViewConfigurationType primaryViewConfigurationType)
	{
		return Begin(SessionBeginInfo(primaryViewConfigurationType));
	}
	
	inline void Session::End(Result &result)
	{
		result = xrEndSession(mInternal);
	}
	
	inline void Session::End()
	{
		Result result;
		End(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline void Session::SyncActions(const ActionsSyncInfo &info, Result &result)
	{
		result = xrSyncActions(mInternal, &(const XrActionsSyncInfo &)(info));
	}
	
	inline void Session::SyncActions(const ActionsSyncInfo &info)
	{
		Result result;
		SyncActions(info, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline void Session::SyncActions(std::initializer_list<ActionSubset> actionSubsets)
	{
		SyncActions(ActionsSyncInfo(actionSubsets));
	}
	
	inline FrameState Session::WaitFrame(const FrameWaitInfo &info, Result &result)
	{
		FrameState state;
		result = xrWaitFrame(mInternal, &(const XrFrameWaitInfo &)(info), &(XrFrameState &)(state));
		
		return state;
	}
	
	inline FrameState Session::WaitFrame()
	{
		Result result;
		auto state = WaitFrame(FrameWaitInfo(), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return state;
	}
	
	inline void Session::BeginFrame(const FrameBeginInfo &info, Result &result)
	{
		result = xrBeginFrame(mInternal, &(const XrFrameBeginInfo &)(info));
	}
	
	inline void Session::BeginFrame()
	{
		Result result;
		BeginFrame(FrameBeginInfo(), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline void Session::EndFrame(const FrameEndInfo &info, Result &result)
	{
		auto infoXr = (const XrFrameEndInfo &)(info);
		
		result = xrEndFrame(mInternal, &infoXr);
	}
	
	inline void Session::EndFrame(Time displayTime, EnvironmentBlendMode environmentBlendMode, std::vector<std::unique_ptr<CompositionLayer>> layers)
	{
		Result result;
		EndFrame(FrameEndInfo(displayTime, environmentBlendMode, std::move(layers)), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	
	inline std::vector<View> Session::LocateViews(const ViewLocateInfo &info, ViewState &state, Result &result)
	{
		auto views =
			detail::Enumerate<View, XrView, xrLocateViews>
			(
				result,
				mInternal,
				&(const XrViewLocateInfo &)(info),
				&(XrViewState &)(state)
			);
		
		const auto viewStateFlags = state.GetFlags();
		
		for (auto &view : views)
		{
			if (viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT)
				view.InvalidateOrientation();
			
			if (viewStateFlags & XR_VIEW_STATE_POSITION_VALID_BIT)
				view.InvalidatePosition();
		}
		
		return views;
	}
	
	inline std::vector<View> Session::LocateViews(ViewConfigurationType viewConfigurationType, Time displayTime, XrSpace space)
	{
		Result result;
		ViewState state;
		auto views = LocateViews(ViewLocateInfo(viewConfigurationType, displayTime, space), state, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return views;
	}
}

#endif
