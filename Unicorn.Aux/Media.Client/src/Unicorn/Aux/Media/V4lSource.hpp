#ifndef Unicorn_Aux_Media_V4lSource_hpp
#define Unicorn_Aux_Media_V4lSource_hpp

#include <atomic>
#include <filesystem>
#include <memory>
#include <thread>
#include <vector>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Source.hpp"
#include "Video/VideoFormat.hpp"

extern "C"
{
	struct v4l2_input;
	struct v4l2_output;
	struct v4l2_audio;
	struct v4l2_audioout;
	struct v4l2_format;
	struct v4l2_buffer;
}

namespace Unicorn::Aux::Media
{
	class V4lSource :
		public Source
	{
		public:
			V4lSource(const std::filesystem::path &path);
			virtual ~V4lSource();

			// TODO: Return poly_variant.
			Utils::poly_flyweight<Video::VideoFormat> GetFormat();
			bool GetSupportsFormat(const Video::VideoFormat &format);
			bool TrySetFormat(const Video::VideoFormat &format);
		private:
			// These values come from V4L API documentation.
			enum class Priority
			{
				Unset		= 0,
				Background	= 1,
				Interactive	= 2,
				Default		= 2,
				Record		= 3,
			};

			// These values come from V4L API documentation.
			enum class Capabilities :
				uint32_t
			{
				VideoCapture			= 0x0000'0001,
				VideoCaptureMultiplane	= 0x0000'1000,
				VideoOutput				= 0x0000'0002,
				VideoOutputMultiplane	= 0x0000'2000,
				VideoMemToMem			= 0x0000'4000,
				VideoMemToMemMultiplane	= 0x0000'8000,
				VideoOverlay			= 0x0000'0004,
				VbiRawCapture			= 0x0000'0010,
				VbiRawOutput			= 0x0000'0020,
				VbiSlicedCapture		= 0x0000'0040,
				VbiSlicedOutput			= 0x0000'0080,
				RdsCapture				= 0x0000'0100,
				VideoOutputOverlay		= 0x0000'0200,
				HardwareFrequencySeek	= 0x0000'0400,
				RdsOutput				= 0x0000'0800,
				Tuner					= 0x0001'0000,
				Audio					= 0x0002'0000,
				Radio					= 0x0004'0000,
				Modulator				= 0x0008'0000,
				SdrCapture				= 0x0010'0000,
				ExtenedPixelFormat		= 0x0020'0000,
				SdrOutput				= 0x0040'0000,
				MetadataCapture			= 0x0080'0000,
				ReadWriteIo				= 0x0100'0000,
				AsyncIo					= 0x0200'0000,
				StreamingIo				= 0x0400'0000,
				MetadataOutput			= 0x0800'0000,
				Touch					= 0x1000'0000,
				LogicalCapabilities		= 0x8000'0000,
			};

			struct VideoInput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Type
				// TODO: ? SelectableAudioInputs
				// TODO: ? Tuner?
				// TODO: ? AnalogVideoStandards
				// TODO: ? Status
				// TODO: ? Capabilities

				VideoInput(const v4l2_input &input);
			};

			struct VideoOutput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Type
				// TODO: ? SelectableAudioInputs
				// TODO: ? Modulator
				// TODO: ? AnalogVideoStandards
				// TODO: ? Capabilities

				VideoOutput(const v4l2_output &output);
			};

			struct AudioInput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Capabilities
				// TODO: ? Mode

				AudioInput(const v4l2_audio &audio);
			};

			struct AudioOutput
			{
				uint32_t Index;
				Utils::Text::utf8 Name;
				// TODO: ? Capabilities
				// TODO: ? Mode

				AudioOutput(const v4l2_audioout &audioout);
			};

			int mFd;

			// Capabilities
			Utils::Text::utf8 mDriverName;
			// TODO: ? mDriverVersion;
			Utils::Text::utf8 mName;
			Utils::Text::utf8 mBusInfo;
			Capabilities mPhysicalCapabilities;
			Capabilities mLogicalCapabilities;

			std::vector<VideoInput> mVideoInputs;
			std::vector<VideoOutput> mVideoOutputs;
			std::vector<AudioInput> mAudioInputs;
			std::vector<AudioOutput> mAudioOutputs;

			std::unique_ptr<v4l2_format> mFormat;

			std::atomic_bool mContinueStreaming;
			std::thread mStreamThread;

			virtual void HandleOpenRead(std::unique_ptr<OutStream> stream) override;

			Priority GetPriority();
			void SetPriority(Priority priority);

			void Queue(v4l2_buffer &buffer);
			bool Dequeue(v4l2_buffer &buffer);
			void HandleStreamThread(std::unique_ptr<OutStream> stream);
	};
}

#endif
