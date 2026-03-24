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

#include "Viewer.hpp"

#include <cmath>

#include <boost/qvm/quat_operations.hpp>
#include <boost/range/adaptor/transformed.hpp>
#include <boost/units/systems/si/time.hpp>

#include "Layer.hpp"
#include "XrUiSession.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::qvm;
using namespace boost::units;
using namespace cupl;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Layers;

struct Viewer::LayerInfo
{
	shared_ptr<Layer> Layer;
	registration<Viewer *> Registration;

	LayerInfo(shared_ptr<class Layer> layer, registration<Viewer *> registration) :
		Layer(move(layer)),
		Registration(move(registration))
	{
	}
};

Viewer::Viewer() :
	Viewer("Viewer")
{
}

Viewer::Viewer(const utf8 &name) :
	Entity(name)
{
	XrUiSession::GetInstance().mViewers.push_back(this);
}

Viewer::~Viewer()
{
	auto &viewers = XrUiSession::GetInstance().mViewers;

	for (auto itr = viewers.begin(); itr != viewers.end(); ++itr)
	{
		if (*itr == this)
		{
			viewers.erase(itr);

			// Iterators invalid, break.
			break;
		}
	}

	for (auto view : mViews)
		delete view;
}

void Viewer::LookAt(const vec<Length, 3> &absoluteTarget)
{
	auto relativeTarget = absoluteTarget - GetAbsolutePosition();

	// TODO: It would be nice if atan2 worked for quantities (which it should since atan2 sort of divides).
	const quat<double> quatZX = roty_quat(atan2(double(-Z(relativeTarget) / si::meters), double(-X(relativeTarget) / si::meters)));
	relativeTarget = quatZX * relativeTarget;
	const quat<double> quatYZ = rotx_quat(atan2(double(Y(relativeTarget) / si::meters), double(-Z(relativeTarget) / si::meters)));

	SetAbsoluteOrientation(quatYZ * quatZX);
}

const vector<const View *> &Viewer::GetViews() const
{
	return mViews;
}

unique_ptr<View> Viewer::AddView(optional<Video::StereoChannel> channel, Space space)
{
	auto view = unique_ptr<View>(new View(this, channel, move(space)));

	mViews.push_back(view.get());

	if (channel)
		mViewsByChannel.emplace(*channel, view.get());

	mViewAdded(view.get());

	return view;
}

void Viewer::RemoveView(View *view)
{
	// TODO: Got to update 

	for (auto itr = mViews.begin(); itr != mViews.end(); ++itr)
	{
		if (*itr == view)
		{
			if (const auto channel = view->GetChannel())
				mViewsByChannel.erase(*channel);

			mViews.erase(itr);
			mViewRemoved(view);
		}
	}
}

size_t Viewer::GetLayersCount() const
{
	return mLayerInfos.size();
}

opaque_const_collection<shared_ptr<Layer>> Viewer::GetLayers()
{
	return mLayerInfos | boost::adaptors::transformed([] (const auto &info) { return info.Layer; });
}

optional<size_t> Viewer::GetLayerIndex(const Layer *layer) const
{
	if (mLayerIndexesByLayer.count(layer))
		return mLayerIndexesByLayer.at(layer);
	else
		return nullopt;
}

void Viewer::AddLayer(shared_ptr<Layer> layer)
{
	AddLayer(move(layer), mLayerInfos.size());
}

void Viewer::AddLayer(shared_ptr<Layer> layer, size_t index)
{
	const auto layerPtr = layer.get();
	mLayerIndexesByLayer.emplace(layer.get(), index);
	const auto layerInfo = mLayerInfos.emplace(mLayerInfos.begin() + index, move(layer), layerPtr->RegisterViewer(this));

	//HandleLayerAdded(layerInfo.Layer);
}

void Viewer::RemoveLayer(Layer *layer)
{
	size_t index = mLayerIndexesByLayer.at(layer);

	mLayerIndexesByLayer.erase(layer);
	const auto layerSp = move(mLayerInfos[index].Layer);
	mLayerInfos.erase(mLayerInfos.begin() + index);

	// TODO: HandleLayerRemove(layerSp);
}

std::vector<LayerFrame> Viewer::Render()
{
	std::vector<LayerFrame> layerFrames;
	layerFrames.reserve(mLayerInfos.size());

	for (const auto &layerInfo : mLayerInfos)
		layerFrames.push_back(layerInfo.Layer->Render(this));

	// TODO: Do we need swapchains? And where do we need them?

	const auto frameTime = steady_clock::now();

	if (mLastFrameTimes.size() >= 3)
		mLastFrameTimes.pop_back();

	mLastFrameTimes.push_front(frameTime);

	return layerFrames;
}

quantity<si::time> Viewer::GetDurationOfLastFrame() const
{
	if (mLastFrameTimes.size() > 1)
		return duration_cast<duration<double>>(mLastFrameTimes[0] - mLastFrameTimes[1]).count() * si::seconds;
	else
		return quantity<si::time>::from_value(numeric_limits<double>::infinity());
}

quantity<si::frequency> Viewer::GetCurrentFramerate() const
{
	const auto now = steady_clock::now();

	if (mLastFrameTimes.size() > 1)
	{
		const quantity<si::time> current = duration_cast<duration<double>>(now - mLastFrameTimes[0]).count() * si::seconds;
		const quantity<si::time> last = duration_cast<duration<double>>(mLastFrameTimes[0] - mLastFrameTimes[1]).count() * si::seconds;

		return 1.0 / max(current, last);
	}
	else if (mLastFrameTimes.size() > 0)
	{
		const quantity<si::time> current = duration_cast<duration<double>>(now - mLastFrameTimes[0]).count() * si::seconds;

		return 1.0 / current;
	}
	else
		return 0.0 / si::seconds;
}

quantity<si::frequency> Viewer::GetAverageFramerate() const
{
	optional<steady_clock::time_point> moreRecentFrameTime;
	optional<duration<double>> averageDuration;

	for (const auto frameTime : mLastFrameTimes)
	{
		if (moreRecentFrameTime)
		{
			const auto duration = *moreRecentFrameTime - frameTime;

			if (averageDuration)
				averageDuration = (*averageDuration + 0.5 * duration) / 1.5;
			else
				averageDuration = duration;
		}

		moreRecentFrameTime = frameTime;
	}

	if (averageDuration)
		return 1.0 / (duration_cast<duration<double>>(*averageDuration).count() * si::seconds);
	else
		return 0.0 / si::seconds;
}
