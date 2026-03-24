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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "StereoSplitter.hpp"

#include "Kros/Aux/Media/Sinks/NullSink.hpp"
#include "Kros/Aux/Media/Control/EndOfStream.hpp"
#include "Kros/Aux/Media/Control/FormatChange.hpp"
#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Nodes;

StereoSplitter::StereoSplitter(enum_set<StereoChannel> channels, bool outputsMono) :
	mSink(CreateSinkPin(bind(&StereoSplitter::HandleOpenWrite, this, _1))),
	mChannels(channels),
	mOutputsMono(outputsMono)
{
	for (const auto channel : mChannels)
		mSources.emplace(channel, CreateSourcePin(bind(&StereoSplitter::HandleOpenRead, this, channel, _1)));
}

std::map<StereoChannel, std::shared_ptr<SourcePin>> StereoSplitter::Connect(const std::shared_ptr<SourcePin> &source)
{
	std::map<StereoChannel, std::shared_ptr<SourcePin>> sourcesSp;
	const auto thisSp = weak_from_this().lock();

	mSink->Connect(source);

	for (const auto &sourceUpByChannel : mSources)
		sourcesSp.emplace(sourceUpByChannel.first, std::shared_ptr<SourcePin>(thisSp, sourceUpByChannel.second.get()));

	return sourcesSp;
}

map<StereoChannel, unique_ptr<InStream>> StereoSplitter::Open(const std::shared_ptr<SourcePin> &source)
{
	map<StereoChannel, unique_ptr<InStream>> inputs;

	mSink->Connect(source);

	for (const auto &sourceByChannel : mSources)
		inputs.emplace(sourceByChannel.first, sourceByChannel.second->Open());

	return inputs;
}

void StereoSplitter::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	TryHandleOpen();
}

void StereoSplitter::HandleOpenRead(StereoChannel channel, unique_ptr<OutStream> stream)
{
	mOutputs.emplace(channel, shared_ptr<OutStream>(stream.release()));
	TryHandleOpen();
}

namespace
{
	bool HasAllOutputs(enum_set<StereoChannel> channels, const map<StereoChannel, shared_ptr<OutStream>> &outputs)
	{
		for (const auto channel : channels)
		{
			if (outputs.count(channel) <= 0)
				return false;
		}
		
		return true;
	}
}

void StereoSplitter::TryHandleOpen()
{
	if (mInput and HasAllOutputs(mChannels, mOutputs))
		HandleOpen(move(mInput), move(mOutputs));
}

void StereoSplitter::HandleOpen(unique_ptr<InStream> input, map<StereoChannel, shared_ptr<OutStream>> outputs)
{
	input->SetConsumerForAll
	(
		[this, outputs { move(outputs) }](auto message)
		{
			Consume(move(message), outputs);
		}
	);
}

poly_flyweight<StreamFormat> StereoSplitter::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat, StereoChannel channel) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat(), channel));
	else
		throw invalid_argument("Input stream format not supported by this node.");
}

poly_flyweight<Frame::Format> StereoSplitter::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat, StereoChannel channel) const
{
	const auto &inputFrameFormat = inputFormat.get();

	if (inputFrameFormat.GetStereoChannels() == mChannels)
	{
		const auto& inputImageFormat = inputFrameFormat.GetImageFormat();

		// TODO: Verify that input frame format uses whole image for each channel.

		const auto stereoEncoding =
			mOutputsMono ? StereoEncoding::GetMonoEncoding() : StereoEncoding::GetSingleChannelEncoding(channel);

		return Video::Frame::Format(StereoFormat(inputImageFormat.get().GetResolution(), stereoEncoding), inputImageFormat);
	}
	else
		throw std::logic_error("Frame format does not use the same channels as Video Stereo Splitter.");
}

void StereoSplitter::Consume(poly_any<Message> in, const map<StereoChannel, shared_ptr<OutStream>> &outputs)
{
	if (auto inFrame = dynamic_cast<Frame *>(&*in))
	{
		for (const auto &outputByChannel : outputs)
		{
			const auto channel = outputByChannel.first;
			auto &output = *outputByChannel.second;

			Frame out(GetConvertedFormat(inFrame->GetFormat(), channel));

			out.SetMediaTimestampInfo(inFrame->GetMediaTimestampInfo());
			out.SetTargetOutputTimestamp(inFrame->GetTargetOutputTimestamp());

			out.GetImage(0) = std::move(inFrame->GetSubimage(channel).GetWholeImage());

			output.Write(std::move(out));
		}
	}
	else if (const auto inFormatChange = dynamic_cast<const Control::FormatChange *>(&*in))
	{
		for (const auto &outputByChannel : outputs)
		{
			const auto channel = outputByChannel.first;
			auto &output = *outputByChannel.second;

			Control::FormatChange out;

			out.SetMediaTimestampInfo(inFormatChange->GetMediaTimestampInfo());
			out.SetTargetOutputTimestamp(inFormatChange->GetTargetOutputTimestamp());
			out.SetStreamFormat(GetConvertedFormat(inFormatChange->GetStreamFormat(), channel));

			output.Write(std::move(out));
		}
	}
	else if (const auto eos = dynamic_cast<const Control::EndOfStream *>(&*in))
	{
		for (const auto &outputByChannel : outputs)
			outputByChannel.second->Write(*eos);
	}
	else
		throw std::logic_error("Message type not supported by Video Stereo Splitter.");
}
