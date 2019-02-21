#ifndef Unicorn_Aux_Media_Video_VideoFormat_hpp
#define Unicorn_Aux_Media_Video_VideoFormat_hpp

#include "Unicorn/Aux/Media/StreamFormat.hpp"
#include "VideoEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	class VideoFormat :
		public StreamFormat
	{
		public:
			virtual ~VideoFormat() = default;

			Utils::poly_flyweight<VideoEncoding> GetEncoding() const;
		protected:
			VideoFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats);
		private:
			virtual Utils::poly_flyweight<StreamEncoding> GetEncodingStreamImpl() const override final;
			virtual Utils::poly_flyweight<VideoEncoding> GetEncodingVideoImpl() const = 0;
	};

	inline VideoFormat::VideoFormat(std::unordered_set<Utils::poly_flyweight<MessageFormat>> &&messageFormats) :
		StreamFormat(std::move(messageFormats))
	{
	}

	inline Utils::poly_flyweight<VideoEncoding> VideoFormat::GetEncoding() const
	{
		return GetEncodingVideoImpl();
	}

	inline Utils::poly_flyweight<StreamEncoding> VideoFormat::GetEncodingStreamImpl() const
	{
		return GetEncodingVideoImpl();
	}
}

#endif
