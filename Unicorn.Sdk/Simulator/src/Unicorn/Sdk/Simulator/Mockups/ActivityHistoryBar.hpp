#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityHistoryBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityHistoryBar_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "ActivityIntent.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	// TODO: Make this a Feature of ActivityHistory or whatever.
	//! \brief The section of the ActivityWindow where the Intent history can be navigated.
	class ActivityHistoryBar :
		public Xr::Widgets::Containers::LinearContainer
	{
		public:
			ActivityHistoryBar();

			void Update(bool isBackAvailable, bool isForwardAvailable);

			template <typename Handler>
			boost::signals2::connection AddBackRequestedHandler(Handler &&handler);

			template <typename Handler>
			boost::signals2::connection AddForwardRequestedHandler(Handler &&handler);
		private:
			boost::signals2::signal<void ()> mBackRequested;
			boost::signals2::signal<void ()> mForwardRequested;

			bool mIsBackAvailable;
			bool mIsForwardAvailable;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mBackButton;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mForwardButton;

			void OnBackRequested();
			void OnForwardRequested();
	};

	template <typename Handler>
	inline boost::signals2::connection ActivityHistoryBar::AddBackRequestedHandler(Handler &&handler)
	{
		return mBackRequested.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ActivityHistoryBar::AddForwardRequestedHandler(Handler &&handler)
	{
		return mForwardRequested.connect(std::forward<Handler>(handler));
	}
}

#endif
