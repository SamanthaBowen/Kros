#ifndef Unicorn_Aux_Media_Video_Nodes_StereoSplitter_hpp
#define Unicorn_Aux_Media_Video_Nodes_StereoSplitter_hpp

#include <map>
#include <Unicorn/Utils/enum_set.hpp>

#include "Unicorn/Aux/Media/Node.hpp"
#include "Unicorn/Aux/Media/Sink.hpp"
#include "Unicorn/Aux/Media/Source.hpp"
#include "Unicorn/Aux/Media/StreamFormat.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/StereoChannel.hpp"

namespace Unicorn::Aux::Media::Video::Nodes
{
	//! \brief Split stereo channels into separate outputs.
	class StereoSplitter :
		public Node
	{
		public:
			//! \param outputsMono Whether the split output videos are retagged as mono (Center), as opposed to half-stereo (either Left or Right).
			StereoSplitter(Utils::enum_set<StereoChannel> channels, bool outputsMono = true);

			std::shared_ptr<SinkPin> GetSinkPin();
			std::shared_ptr<SourcePin> GetSourcePin(StereoChannel channel);

			std::map<StereoChannel, std::shared_ptr<SourcePin>> Connect(Source &source);
			std::map<StereoChannel, std::shared_ptr<SourcePin>> Connect(const std::shared_ptr<SourcePin> &source);
			std::map<StereoChannel, std::unique_ptr<InStream>> Open(Source &source);
			std::map<StereoChannel, std::unique_ptr<InStream>> Open(const std::shared_ptr<SourcePin> &source);
		private:
			std::unique_ptr<SinkPin> mSink;
			std::map<StereoChannel, std::unique_ptr<SourcePin>> mSources;

			std::unique_ptr<InStream> mInput;
			std::map<StereoChannel, std::shared_ptr<OutStream>> mOutputs;

			Utils::enum_set<StereoChannel> mChannels;
			bool mOutputsMono;

			void HandleOpenWrite(std::unique_ptr<InStream> stream);
			void HandleOpenRead(StereoChannel channel, std::unique_ptr<OutStream> stream);
			void TryHandleOpen();

			Utils::poly_flyweight<StreamFormat> GetConvertedFormat(const Utils::poly_flyweight<StreamFormat> &inputFormat, StereoChannel channel) const;
			Utils::poly_flyweight<Frame::Format> GetConvertedFormat(const Utils::poly_flyweight<Frame::Format> &inputFormat, StereoChannel channel) const;
			void HandleOpen(std::unique_ptr<InStream> input, std::map<StereoChannel, std::shared_ptr<OutStream>> outputs);
			void Consume(Utils::poly_any<Message> in, const std::map<StereoChannel, std::shared_ptr<OutStream>> &outputs);
	};

	inline std::shared_ptr<SinkPin> StereoSplitter::GetSinkPin()
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SinkPin>(weak_from_this().lock(), mSink.get());
	}

	inline std::shared_ptr<SourcePin> StereoSplitter::GetSourcePin(StereoChannel channel)
	{
		// shared_ptr aliasing constructor
		return std::shared_ptr<SourcePin>(weak_from_this().lock(), mSources[channel].get());
	}

	inline std::map<StereoChannel, std::shared_ptr<SourcePin>> StereoSplitter::Connect(Source &source)
	{
		return Connect(source.GetPin());
	}

	inline std::map<StereoChannel, std::unique_ptr<InStream>> StereoSplitter::Open(Source &source)
	{
		return Open(source.GetPin());
	}
}

#endif
