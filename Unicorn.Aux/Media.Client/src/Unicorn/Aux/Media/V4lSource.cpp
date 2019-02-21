#include "V4lSource.hpp"

#include <fcntl.h>
#include <libv4l2.h>
#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "EndOfStream.hpp"
#include "FormatChange.hpp"
#include "Video/Frame.hpp"
#include "Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

namespace
{
	template <typename... TArgs>
	inline int V4lIoctl(int fd, unsigned long request, TArgs... args)
	{
		return ioctl(fd, request, args...);
	}

	template <size_t Size>
	utf8 MakeString(const unsigned char (&cstr)[Size])
	{
		const char *begin = (const char *)(cstr);
		const char *end = (const char *)(memchr(begin, '\0', Size));
		return utf8(begin, end ? end : (begin + Size));
	}

	template <typename V4lObj, typename IntR, typename UncObj>
	void Enumerate(int fd, IntR request, vector<UncObj> &objects)
	{
		V4lObj obj;
		obj.index = 0;
		int errorCode;

		do
		{
			check(V4lIoctl(fd, request, &obj), errorCode);

			switch (errorCode)
			{
				case 0:
					objects.emplace_back(obj);
					break;
				case int(errc::invalid_argument):
					// We reached passed the bounds.
					break;
				case int(errc::inappropriate_io_control_operation):
					// The device (or the driver), does not support this kind of enumerable.
					break;
				default:
					throw PosixError(errorCode);
			}

			++(obj.index);
		}
		while (errorCode == 0);
	}

	uint32_t ToV4l(BufferEncoding encoding)
	{
		switch (encoding)
		{
			case BufferEncoding::UYVY:
				return V4L2_PIX_FMT_UYVY;
			case BufferEncoding::YUYV:
				return V4L2_PIX_FMT_YUYV;
			case BufferEncoding::B8G8R8:
				return V4L2_PIX_FMT_BGR24;
			case BufferEncoding::Mjpeg:
				return V4L2_PIX_FMT_MJPEG;
		}

		throw logic_error("Not yet implemented.");
	}

	BufferEncoding FromV4lPixFmt(uint32_t pixFmt)
	{
		switch (pixFmt)
		{
			case V4L2_PIX_FMT_UYVY:
				return BufferEncoding::UYVY;
			case V4L2_PIX_FMT_YUYV:
				return BufferEncoding::YUYV;
			case V4L2_PIX_FMT_BGR24:
				return BufferEncoding::B8G8R8;
			case V4L2_PIX_FMT_MJPEG:
				return BufferEncoding::Mjpeg;
		}

		throw logic_error("Not yet implemented.");
	}

	v4l2_colorspace ToV4l(const shared_ptr<const IccProfile> &colorspace)
	{
		if (colorspace == IccProfile::GetSrgbProfile())
			return V4L2_COLORSPACE_SRGB;
		else
			throw logic_error("Not yet implemented.");
	}

	shared_ptr<const IccProfile> FromV4l(v4l2_colorspace colorspace)
	{
		switch (V4L2_COLORSPACE_SRGB)
		{
			case V4L2_COLORSPACE_SRGB:
				return IccProfile::GetSrgbProfile();
		}

		throw logic_error("Not yet implemented.");
	}

	void ToV4l(const VideoFormat &unicorn, v4l2_format &v4l)
	{
		memset(&v4l, 0, sizeof(v4l));

		if (const IntraframeFormat *intraframe = dynamic_cast<const IntraframeFormat *>(&unicorn))
		{
			const BufferFormat &bufferFormat = intraframe->GetFrameFormat().GetBufferFormat();
			const auto &planes = bufferFormat.GetPlanes();

			if (planes.size() == 1)
			{
				v4l.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
				v4l2_pix_format &v4lPixFormat = v4l.fmt.pix;

				v4lPixFormat.width = X(bufferFormat.GetResolution());
				v4lPixFormat.height = Y(bufferFormat.GetResolution());
				v4lPixFormat.pixelformat = ToV4l(bufferFormat.GetEncoding());
				v4lPixFormat.field = V4L2_FIELD_NONE;
				v4lPixFormat.bytesperline = planes[0].RowDataSize.value_or(0);
				v4lPixFormat.colorspace = ToV4l(bufferFormat.GetColorspace());
				v4lPixFormat.priv = 0;
			}
			else
				throw logic_error("Not yet implemented.");
		}
		else
			throw logic_error("Not yet implemented.");
	}

	poly_flyweight<VideoFormat> FromV4l(const v4l2_pix_format &v4l)
	{
		switch (v4l.field)
		{
			case V4L2_FIELD_NONE:
			{
				if (v4l.priv == V4L2_PIX_FMT_PRIV_MAGIC)
				{
					if (v4l.flags != 0)
						throw logic_error("Extended Format Flags not yet supported.");

					if (v4l.ycbcr_enc != V4L2_YCBCR_ENC_DEFAULT)
						throw logic_error("Colorspace override not yet supported.");

					if (v4l.quantization != V4L2_QUANTIZATION_DEFAULT)
						throw logic_error("Alternative color quantization not yet supported.");

					if (v4l.xfer_func != V4L2_XFER_FUNC_DEFAULT)
						throw logic_error("Alternative color transform function not yet supported.");
				}

				const vec<uint32_t, 2> resolution { v4l.width, v4l.height };
				const auto encoding = FromV4lPixFmt(v4l.pixelformat);

				// TODO: Use C++20 designated initializers once they are available.
				BufferFormat::PlaneFormat plane;

				plane.RowDataSize = (v4l.bytesperline != 0) ? optional<size_t>(v4l.bytesperline) : optional<size_t>(nullopt);

				return
					IntraframeFormat
					(
						FrameFormat
						(
							BufferFormat
							(
								resolution,
								encoding,
								FromV4l(v4l2_colorspace(v4l.colorspace)),
								vector<BufferFormat::PlaneFormat> { plane }
							)
						)
					);
			}
				break;
		}

		throw logic_error("Not yet implemented.");
	}

	poly_flyweight<VideoFormat> FromV4l(const v4l2_format &v4l)
	{
		switch (v4l.type)
		{
			case V4L2_BUF_TYPE_VIDEO_CAPTURE:
				return FromV4l(v4l.fmt.pix);
		}

		throw logic_error("Not yet implemented.");
	}
}

V4lSource::VideoInput::VideoInput(const v4l2_input &input)
{
	Index = input.index;
	Name = MakeString(input.name);
}

V4lSource::VideoOutput::VideoOutput(const v4l2_output &output)
{
	Index = output.index;
	Name = MakeString(output.name);
}

V4lSource::AudioInput::AudioInput(const v4l2_audio &audio)
{
	Index = audio.index;
	Name = MakeString(audio.name);
}

V4lSource::AudioOutput::AudioOutput(const v4l2_audioout &audioout)
{
	Index = audioout.index;
	Name = MakeString(audioout.name);
}

V4lSource::V4lSource(const path &path) :
	mFd(check(v4l2_open(path.native().c_str(), O_RDWR | O_NONBLOCK))),
	mContinueStreaming(false)
{
	v4l2_capability caps;

	check(V4lIoctl(mFd, VIDIOC_QUERYCAP, &caps));

	mDriverName = MakeString(caps.driver);
	mName = MakeString(caps.card);
	mBusInfo = MakeString(caps.bus_info);
	mPhysicalCapabilities = Capabilities(caps.capabilities);
	mLogicalCapabilities = Capabilities(caps.device_caps);

	SetPriority(Priority::Record);

	Enumerate<v4l2_input>(mFd, VIDIOC_ENUMINPUT, mVideoInputs);
	Enumerate<v4l2_output>(mFd, VIDIOC_ENUMOUTPUT, mVideoOutputs);
	Enumerate<v4l2_audio>(mFd, VIDIOC_ENUMAUDIO, mAudioInputs);
	Enumerate<v4l2_audioout>(mFd, VIDIOC_ENUMAUDOUT, mAudioOutputs);

	// TODO: ...
}

V4lSource::~V4lSource()
{
	mContinueStreaming = false;

	if (mStreamThread.joinable())
		mStreamThread.join();

	v4l2_close(mFd);
}

void V4lSource::HandleOpenRead(unique_ptr<OutStream> stream)
{
	if (mContinueStreaming.exchange(true))
		throw logic_error("This video source only supports one stream.");

	if (mStreamThread.joinable())
		mStreamThread.join();

	mStreamThread = thread(&V4lSource::HandleStreamThread, this, move(stream));
}

V4lSource::Priority V4lSource::GetPriority()
{
	Priority priority;

	check(V4lIoctl(mFd, VIDIOC_G_PRIORITY, &priority));
	return priority;
}

void V4lSource::SetPriority(V4lSource::Priority priority)
{
	check(V4lIoctl(mFd, VIDIOC_S_PRIORITY, &priority));
}

poly_flyweight<Video::VideoFormat> V4lSource::GetFormat()
{
	// TODO: Only query if mFormat is null?
	v4l2_format formatV4l;
	memset(&formatV4l, 0, sizeof(formatV4l));
	formatV4l.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

	check(V4lIoctl(mFd, VIDIOC_G_FMT, &formatV4l));
	return FromV4l(formatV4l);
}

bool V4lSource::GetSupportsFormat(const Video::VideoFormat &format)
{
	v4l2_format formatV4l;
	memset(&formatV4l, 0, sizeof(formatV4l));

	ToV4l(format, formatV4l);

	int errorCode;
	check(V4lIoctl(mFd, VIDIOC_TRY_FMT, &formatV4l), errorCode);

	switch (errorCode)
	{
		case 0:
			return true;
		case int(errc::invalid_argument):
			return false;
		default:
			throw PosixError(errorCode);
	}
}

bool V4lSource::TrySetFormat(const VideoFormat &format)
{
	v4l2_format formatV4l;
	memset(&formatV4l, 0, sizeof(formatV4l));

	ToV4l(format, formatV4l);

	int errorCode;
	check(V4lIoctl(mFd, VIDIOC_S_FMT, &formatV4l), errorCode);

	switch (errorCode)
	{
		case 0:
			mFormat = make_unique<v4l2_format>(formatV4l);
			return true;
		case int(errc::invalid_argument):
			return false;
		default:
			throw PosixError(errorCode);
	}
}

void V4lSource::Queue(v4l2_buffer &buffer)
{
	check(V4lIoctl(mFd, VIDIOC_QBUF, &buffer));
}

bool V4lSource::Dequeue(v4l2_buffer &buffer)
{
	int errorCode;

	check(V4lIoctl(mFd, VIDIOC_DQBUF, &buffer), errorCode);

	switch (errorCode)
	{
		case 0:
			return true;
		case int(errc::operation_would_block):
			return false;
		default:
			throw PosixError(errorCode);
	}
}

void V4lSource::HandleStreamThread(unique_ptr<OutStream> stream)
{
	const auto streamFormat = poly_flyweight(static_cast<const IntraframeFormat &>(GetFormat().get()));

	stream->Write<FormatChange>
	(
		FormatChange::Format(),
		[&streamFormat](FormatChange &formatChange)
		{
			formatChange.SetStreamTimestamp(steady_clock::duration::zero());
			formatChange.SetStreamFormat(streamFormat);
		}
	);

	const auto frameFormat = streamFormat.get().GetFrameFormat();
	const size_t buffersCount = stream->GetBuffersCount(frameFormat);
	unique_ptr<v4l2_buffer[]> buffers = make_unique<v4l2_buffer[]>(buffersCount);

	v4l2_requestbuffers request;

	memset(&request, 0, sizeof(request));
	request.count = buffersCount;
	request.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
	request.memory = V4L2_MEMORY_MMAP;

	check(V4lIoctl(mFd, VIDIOC_REQBUFS, &request));

	v4l2_buffer dequedBufferV4l;
	memset(&dequedBufferV4l, 0, sizeof(dequedBufferV4l));
	dequedBufferV4l.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
	dequedBufferV4l.memory = V4L2_MEMORY_MMAP;

	{
		size_t bufferIndex;

		while (stream->Allocate(frameFormat, bufferIndex))
		{
			auto &bufferV4l = buffers[bufferIndex];

			memset(&bufferV4l, 0, sizeof(bufferV4l));
			bufferV4l = dequedBufferV4l;
			bufferV4l.index = bufferIndex;
			bufferV4l.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
			bufferV4l.memory = V4L2_MEMORY_MMAP;

			V4lIoctl(mFd, VIDIOC_QUERYBUF, &bufferV4l);

			const size_t memSize = bufferV4l.length;
			void *const memData =
				mmap
				(
					nullptr, memSize,
					PROT_READ | PROT_WRITE,
					MAP_SHARED,
					mFd,
					bufferV4l.m.offset
				);

			if (memData == MAP_FAILED)
				throw runtime_error("Memory Mapping failed.");

			auto &plane = stream->GetBuffer<Frame>(frameFormat, bufferIndex).GetBuffer().GetPlane(0);
			plane.InitializeData(detail::Memory(memData, memSize, [](byte *data, size_t size) { munmap(data, size); }));

			Queue(buffers[bufferIndex]);
		}
	}

	// The argument taken by VIDIOC_STREAMON is undocumented, but examples seem to use a V4L buffer type.
	const int streamArg = V4L2_BUF_TYPE_VIDEO_CAPTURE;
	check(V4lIoctl(mFd, VIDIOC_STREAMON, &streamArg));
	steady_clock::duration streamStart;

	{
		timespec streamStartTimespec;
		clock_gettime(CLOCK_MONOTONIC, &streamStartTimespec);
		streamStart = seconds(streamStartTimespec.tv_sec) + nanoseconds(streamStartTimespec.tv_nsec);
	}

	while (mContinueStreaming)
	{
		// queue buffers released by readers
		{
			size_t bufferIndex;

			while (mContinueStreaming && stream->Allocate(frameFormat, bufferIndex))
				Queue(buffers[bufferIndex]);
		}

		// dequeue buffers for writer to produce
		while (mContinueStreaming && Dequeue(dequedBufferV4l))
		{
			const size_t bufferIndex = dequedBufferV4l.index;
			auto &buffer = stream->GetBuffer<Frame>(frameFormat, bufferIndex);
			auto &bufferV4l = buffers[bufferIndex];
			bufferV4l = dequedBufferV4l;

			buffer.GetBuffer().GetPlane(0).SetDataSize(bufferV4l.bytesused);

			if (bufferV4l.field != V4L2_FIELD_NONE)
				throw logic_error("Interlaced Formats not yet supported.");

			if (bufferV4l.flags & V4L2_BUF_FLAG_TIMESTAMP_MONOTONIC)
			{
				switch (bufferV4l.flags & V4L2_BUF_FLAG_TSTAMP_SRC_MASK)
				{
					case V4L2_BUF_FLAG_TSTAMP_SRC_EOF:
					{
						const auto timestampTimespec = bufferV4l.timestamp;
						steady_clock::duration timestamp = seconds(timestampTimespec.tv_sec) + microseconds(timestampTimespec.tv_usec);
						buffer.SetStreamTimestamp(timestamp - streamStart);
					}
						break;
					case V4L2_BUF_FLAG_TSTAMP_SRC_SOE:
					{
						// HACK: This is wrong because Stream Timestamps are supposed to be for completed messages, not the start of exposure.
						// TODO: Generate a correct timestamp.

						const auto timestampTimespec = bufferV4l.timestamp;
						steady_clock::duration timestamp = seconds(timestampTimespec.tv_sec) + microseconds(timestampTimespec.tv_usec);
						buffer.SetStreamTimestamp(timestamp - streamStart);
					}
						break;
					default:
						throw logic_error("Timestamp source not yet supported.");
						break;
				}
			}
			else
				throw logic_error("Requires frame timestamp.");

			stream->Produce(frameFormat, bufferIndex);
		}
	}

	steady_clock::duration streamEnd;

	{
		timespec streamEndTimespec;
		clock_gettime(CLOCK_MONOTONIC, &streamEndTimespec);
		streamEnd = seconds(streamEndTimespec.tv_sec) + nanoseconds(streamEndTimespec.tv_nsec);
	}

	stream->Write<EndOfStream>
	(
		EndOfStream::Format(),
		[streamEnd, streamStart](EndOfStream &eos)
		{
			eos.SetStreamTimestamp(streamEnd - streamStart);
		}
	);

	check(V4lIoctl(mFd, VIDIOC_STREAMOFF, &streamArg));
}
