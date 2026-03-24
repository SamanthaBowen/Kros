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

#ifndef Kros_XrUi_Widgets_detail_ButtonBlock_hpp
#define Kros_XrUi_Widgets_detail_ButtonBlock_hpp

#include <memory>
#include <unordered_map>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/SimpleUiElement.hpp"

namespace Kros::XrUi
{
	namespace Gestures
	{
		class RelativeGrab;
		class RelativePush;
	}

	namespace Widgets
	{
		class ButtonBase;
	}

	namespace Widgets::detail
	{
		class ButtonBlock :
			public SimpleUiElement
		{
			friend ButtonBase;

			public:
				ButtonBlock();

				Geometry::Length GetMinZ() const;
				void SetMinZ(Geometry::Length minZ);

				Geometry::Length GetMaxZ() const;
				void SetMaxZ(Geometry::Length maxZ);

				void CancelAllGestures();
			protected:
				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			private:
				struct GrabInfo
				{
					std::shared_ptr<Gestures::RelativeGrab> Relative;
					Geometry::Length Travel;
					boost::signals2::scoped_connection MoveConnection;

					GrabInfo(const std::shared_ptr<Gestures::RelativeGrab> &relative, boost::signals2::connection &&moveConnection);
				};

				struct PushInfo
				{
					boost::signals2::scoped_connection BoxChangedConnection;
					boost::signals2::scoped_connection UnmadeConnection;

					PushInfo
					(
						boost::signals2::connection &&boxChangedConnection,
						boost::signals2::connection &&unmadeConnection
					);
				};

				Geometry::Length mMinZ;
				Geometry::Length mMaxZ;

				std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
				bool mIsHighlighted;

				std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;
				std::unordered_map<std::shared_ptr<Gestures::Push>, PushInfo> mPushes;

				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				void UpdateParts();

				virtual bool GetGrabTargetableImpl() const override;
				virtual bool GetPushTargetableImpl() const override;

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &grab) override;
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &grab) override;

				void HandleGrabMoved(const std::shared_ptr<Gestures::RelativeGrab> &grab, const std::optional<Pose> &grabPoseOld, const std::optional<Pose> &grabPoseNew);

				void HandlePushBoxChanged
				(
					const std::shared_ptr<Gestures::Push> &push,
					const std::optional<Geometry::Box> &pushBoxOld,
					const std::optional<Geometry::Box> &pushBoxNew
				);
		};
	}
}

#endif
