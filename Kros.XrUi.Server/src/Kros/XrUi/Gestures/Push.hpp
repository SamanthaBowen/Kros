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

#ifndef Kros_XrUi_Gestures_Push_hpp
#define Kros_XrUi_Gestures_Push_hpp

#include <boost/signals2/signal.hpp>

#include "Gesture.hpp"
#include "PushInfo.hpp"

namespace Kros::XrUi::Gestures
{
	class RelativePush;

	//! \brief Represents a push gesture.
	class Push :
		public Gesture
	{
		friend RelativePush;

		public:
			std::optional<PushInfo> GetInfoRelativeTo(Geometry::Space space) const;
			std::optional<Geometry::Box> GetBoxRelativeTo(Geometry::Space space) const;
			std::optional<boost::qvm::vec<double, 3>> GetDirectionRelativeTo(Geometry::Space space) const;
			std::optional<Pose> GetPoseRelativeTo(Geometry::Space space) const;

			template <typename Func>
			boost::signals2::connection AddInfoChangedHandler(const Geometry::Space &base, Func &&func);

			template <typename Func>
			boost::signals2::connection AddBoxChangedHandler(const Geometry::Space &base, Func &&func);
		protected:
			Geometry::Space mSpace;
			PushInfo mInfo;

			boost::signals2::signal<void (const PushInfo &, const PushInfo &)> mInfoChanged;

			Push(Viewer *viewer, Geometry::Space space);
			Push(Viewer *viewer, Geometry::Space space, const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);
		private:
			std::unordered_map<Entity*, boost::signals2::scoped_connection> mEnteredEntities;

			virtual void InjectInto(Root *root) override;

			bool TryEnter(Entity *entity);
			bool TryEnter(Entity *entity, Pose entityPoseRelativeToSpace);
			void Exit(Entity *entity);
	};

	class AbsolutePush :
		public Push
	{
		public:
			AbsolutePush(Viewer *viewer, Geometry::Space space);
			AbsolutePush(Viewer *viewer, Geometry::Space space, const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			using Gesture::Unmake;

			void SetInfo(const PushInfo &info);
			void SetPose(const Pose &pose);
			void SetBox(const Geometry::Box &box);
			void SetDirection(const boost::qvm::vec<double, 3> &direction);
	};
}

#include "RelativePush.hpp"

namespace Kros::XrUi::Gestures
{
	template <typename Handler>
	boost::signals2::connection Push::AddInfoChangedHandler(const Geometry::Space &base, Handler &&handler)
	{
		return
			std::make_shared<Gestures::RelativePush>
			(
				std::static_pointer_cast<Push>(shared_from_this()),
				base
			)
				->AddInfoChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Push::AddBoxChangedHandler(const Geometry::Space &base, Handler &&handler)
	{
		return
			AddInfoChangedHandler
			(
				base,
				[handler { std::forward<Handler>(handler) }]
				(const auto &oi, const auto &ni)
				{
					std::optional<Geometry::Box> ob;
					std::optional<Geometry::Box> nb;

					if (ob)
						ob = oi->GetBox();
					if (ni)
						nb = ni->GetBox();

					if (ob != nb)
						handler(ob, nb);
				}
			);
	}
}

#endif
