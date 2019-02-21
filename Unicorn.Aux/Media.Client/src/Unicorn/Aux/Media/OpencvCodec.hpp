#ifndef Unicorn_Aux_Media_OpencvCodec_hpp
#define Unicorn_Aux_Media_OpencvCodec_hpp

#include <atomic>
#include <thread>

#include "SimpleCodec.hpp"
#include "Video/Frame.hpp"

namespace Unicorn::Aux::Media
{
	class OpencvCodec final :
		public SimpleCodec<Video::Frame, Video::Frame>
	{
		public:
			virtual ~OpencvCodec() = default;

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Video::Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Video::Frame::Format> &inputFormat
			) const override final;
		protected:
			virtual void ConvertImpl(const Video::Frame &in, Video::Frame &out) const override final;
	};
}

#endif
