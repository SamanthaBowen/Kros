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

#ifdef KROS_WITH_MEDIAPIPE

#include "MediapipeHandsDebugFilter.hpp"

#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>

#include "SkiaInterop.hpp"

using namespace std;
using namespace mediapipe;
using namespace mediapipe_solutions;
using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Sdk::Simulator::Controllers::detail;

poly_flyweight<StreamFormat> MediapipeHandsDebugFilter::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> MediapipeHandsDebugFilter::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	return inputFormat;
}

void MediapipeHandsDebugFilter::UpdateLandmarks
(
	enum_map
	<
		StereoChannel,
		unordered_map<Handedness, HandNormalizedLandmarkList>
	>
	landmarks
)
{
	unique_lock lk { mMutex };

	mLandmarks = move(landmarks);
}

namespace
{
	struct DepthSorter
	{
		double operator ()(const pair<HandLandmark, NormalizedLandmark> &lhs, const pair<HandLandmark, NormalizedLandmark> &rhs) const
		{
			return -lhs.second.z() < -rhs.second.z();
		}
	};

	SkColor4f GetJointColor(Handedness hand, HandLandmark joint)
	{
		float u = 0;
		float v = 0;

		switch (joint)
		{
			case HandLandmark::WRIST:
				u = 1.0; v = 1.0;
				break;
			case HandLandmark::THUMB_CMC:
				u = 0.875; v = 0.875;
				break;
			case HandLandmark::THUMB_MCP:
				u = 0.75; v = 0.75;
				break;
			case HandLandmark::THUMB_IP:
				u = 0.625; v = 0.625;
				break;
			case HandLandmark::THUMB_TIP:
				u = 0.5; v = 0.5;
				break;
			case HandLandmark::INDEX_FINGER_MCP:
				u = 0.875; v = 1.0;
				break;
			case HandLandmark::INDEX_FINGER_PIP:
				u = 0.875; v = 0.75;
				break;
			case HandLandmark::INDEX_FINGER_DIP:
				u = 0.875; v = 0.5;
				break;
			case HandLandmark::INDEX_FINGER_TIP:
				u = 0.875; v = 0.25;
				break;
			case HandLandmark::MIDDLE_FINGER_MCP:
				u = 0.75; v = 1.0;
				break;
			case HandLandmark::MIDDLE_FINGER_PIP:
				u = 0.75; v = 0.75;
				break;
			case HandLandmark::MIDDLE_FINGER_DIP:
				u = 0.75; v = 0.5;
				break;
			case HandLandmark::MIDDLE_FINGER_TIP:
				u = 0.75; v = 0.25;
				break;
			case HandLandmark::RING_FINGER_MCP:
				u = 0.625; v = 1.0;
				break;
			case HandLandmark::RING_FINGER_PIP:
				u = 0.625; v = 0.75;
				break;
			case HandLandmark::RING_FINGER_DIP:
				u = 0.625; v = 0.5;
				break;
			case HandLandmark::RING_FINGER_TIP:
				u = 0.625; v = 0.25;
				break;
			case HandLandmark::PINKY_MCP:
				u = 0.5; v = 1.0;
				break;
			case HandLandmark::PINKY_PIP:
				u = 0.5; v = 0.75;
				break;
			case HandLandmark::PINKY_DIP:
				u = 0.5; v = 0.5;
				break;
			case HandLandmark::PINKY_TIP:
				u = 0.5; v = 0.25;
				break;
		}

		switch (hand)
		{
			case Handedness::LEFT:
				return SkColor4f { v, u, 0, 1 };
			case Handedness::RIGHT:
				return SkColor4f { 0, u, v, 1 };
		}
	}

	optional<HandLandmark> GetParentSite(HandLandmark site)
	{
		switch (site)
		{
			case HandLandmark::WRIST:
				return nullopt;
			case HandLandmark::THUMB_CMC:
				return HandLandmark::WRIST;
			case HandLandmark::THUMB_MCP:
				return HandLandmark::THUMB_CMC;
			case HandLandmark::THUMB_IP:
				return HandLandmark::THUMB_MCP;
			case HandLandmark::THUMB_TIP:
				return HandLandmark::THUMB_IP;
			case HandLandmark::INDEX_FINGER_MCP:
				return HandLandmark::WRIST;
			case HandLandmark::INDEX_FINGER_PIP:
				return HandLandmark::INDEX_FINGER_MCP;
			case HandLandmark::INDEX_FINGER_DIP:
				return HandLandmark::INDEX_FINGER_PIP;
			case HandLandmark::INDEX_FINGER_TIP:
				return HandLandmark::INDEX_FINGER_DIP;
			case HandLandmark::MIDDLE_FINGER_MCP:
				return HandLandmark::WRIST;
			case HandLandmark::MIDDLE_FINGER_PIP:
				return HandLandmark::MIDDLE_FINGER_MCP;
			case HandLandmark::MIDDLE_FINGER_DIP:
				return HandLandmark::MIDDLE_FINGER_PIP;
			case HandLandmark::MIDDLE_FINGER_TIP:
				return HandLandmark::MIDDLE_FINGER_DIP;
			case HandLandmark::RING_FINGER_MCP:
				return HandLandmark::WRIST;
			case HandLandmark::RING_FINGER_PIP:
				return HandLandmark::RING_FINGER_MCP;
			case HandLandmark::RING_FINGER_DIP:
				return HandLandmark::RING_FINGER_PIP;
			case HandLandmark::RING_FINGER_TIP:
				return HandLandmark::RING_FINGER_DIP;
			case HandLandmark::PINKY_MCP:
				return HandLandmark::WRIST;
			case HandLandmark::PINKY_PIP:
				return HandLandmark::PINKY_MCP;
			case HandLandmark::PINKY_DIP:
				return HandLandmark::PINKY_PIP;
			case HandLandmark::PINKY_TIP:
				return HandLandmark::PINKY_DIP;
		}
	}
}

void MediapipeHandsDebugFilter::Convert(Frame &&in, Frame &out)
{
	for (size_t i = 0; i < in.GetImageCount(); ++i)
		out.GetImage(i) = move(in.GetImage(i));

	SkPaint fill(SkColor4f { 1.0, 0.0, 1.0, 1.0 });
	SkPaint stroke(SkColor4f { 1.0, 0.0, 0.0, 1.0 });

	fill.setStyle(SkPaint::Style::kFill_Style);
	stroke.setStyle(SkPaint::Style::kStroke_Style);
	stroke.setStrokeWidth(2);

	unique_lock lk { mMutex };

	for (const auto &view : mLandmarks)
	{
		const auto &subimage = out.GetSubimage(view.first);

		if (!subimage.GetIsWholeImage())
			throw logic_error("Internal Kros Error: Must be whole image per stereo channel.");

		auto canvas = MakeSkiaCanvas(&(subimage.GetWholeImage()));
		const auto width = canvas->imageInfo().width();
		const auto height = canvas->imageInfo().height();

		for (const auto &hand : view.second)
		{
			multiset<pair<HandLandmark, NormalizedLandmark>, DepthSorter> sortedLandmarks;

			for (size_t i = 0; i < hand.second.landmark_size(); ++i)
				sortedLandmarks.emplace(HandLandmark(i), hand.second.landmark(i));

			for (const auto &landmark : sortedLandmarks)
			{
				fill.setColor4f(GetJointColor(hand.first, landmark.first));

				constexpr const double depthScale = -16;

				const auto x = width - landmark.second.x() * width;
				const auto y = landmark.second.y() * height;
				const auto radius = 16 + depthScale * landmark.second.z();

				if (const auto parentSite = GetParentSite(landmark.first))
				{
					const auto px = width - hand.second.landmark(*parentSite).x() * width;
					const auto py = hand.second.landmark(*parentSite).y() * height;

					canvas->drawLine(px, py, x, y, stroke);
				}

				canvas->drawCircle(x, y, radius, fill);
				canvas->drawCircle(x, y, radius, stroke);
			}
		}
	}
}

#endif
