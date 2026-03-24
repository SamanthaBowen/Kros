/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_Events_event_hpp
#define Kros_Utils_Events_event_hpp

#include <functional>
#include <memory>
#include <unordered_map>
#include <utility>

#include <boost/thread/shared_mutex.hpp>

namespace Kros::Utils::Events
{
	class subscription;

	class event_base
	{
		public:
			virtual void unsubscribe(subscription& sub) = 0;
		protected:
			~event_base() = default;
	};

	class subscription
	{
		template <typename F>
		friend class event;

		public:
			subscription() = delete;
			subscription(const subscription &) = delete;
			subscription(subscription &&other) = delete;

			~subscription()
			{
				unsubscribe();
			}

			inline void unsubscribe()
			{
				mEvent->unsubscribe(*this);
			}
		private:
			event_base *mEvent;

			subscription(event_base *ev) :
				mEvent(ev)
			{
			}
	};

	template <typename F>
	class event;

	template <typename... TArgs>
	class event<void(TArgs...)> :
		private event_base
	{
		public:
			template <typename F>
			std::unique_ptr<subscription> subscribe(F &&f)
			{
				subscription *sub = new subscription(this);

				{
					boost::unique_lock<boost::shared_mutex> lock(mMutex);

					mSubscribers[sub] = f;
				}

				return std::unique_ptr<subscription>(sub);
			}

			virtual void unsubscribe(subscription& sub) override
			{
				boost::unique_lock<boost::shared_mutex> lock(mMutex);

				sub.mEvent = nullptr;
				mSubscribers.erase(&sub);
			}
		protected:
			~event()
			{
				boost::unique_lock<boost::shared_mutex> lock(mMutex);

				for (auto &&sub : mSubscribers)
					sub.first->mEvent = nullptr;

				mSubscribers.clear();
			}

			void invoke(TArgs... args)
			{
				boost::shared_lock<boost::shared_mutex> lock(mMutex);

				for (auto &&sub : mSubscribers)
					sub.second(args...);
			}
		private:
			boost::shared_mutex mMutex;
			std::unordered_map<subscription *, std::function<void(TArgs...)>> mSubscribers;
	};
}

#endif
