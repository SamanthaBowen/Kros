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

#ifndef Kros_Aux_Media_Video_Codecs_OpencvCodec_hpp
#define Kros_Aux_Media_Video_Codecs_OpencvCodec_hpp

#include <atomic>
#include <thread>

#include "Kros/Aux/Media/BufferPool.hpp"
#include "Kros/Aux/Media/SimpleConverter.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"

namespace Kros::Aux::Media::Video::Codecs
{
	//! SimpleConverter between image encodings using OpenCV.
	class OpencvCodec final :
		public SimpleConverter<Frame, Frame>
	{
		public:
			OpencvCodec(ImageEncoding outputEncoding = ImageEncoding::B8G8R8);
			virtual ~OpencvCodec() = default;

			virtual Utils::poly_flyweight<StreamFormat> GetConvertedFormat
			(
				const Utils::poly_flyweight<StreamFormat> &inputFormat
			) const override final;

			virtual Utils::poly_flyweight<Frame::Format> GetConvertedFormat
			(
				const Utils::poly_flyweight<Frame::Format> &inputFormat
			) const override final;
		protected:
			virtual void Convert(Frame&& in, Frame& out) override final;
		private:
			BufferPool mBufferPool;
			ImageEncoding mOutputEncoding;

			void Convert(Image&& in, Image& out, int ocvConversionCode);
			void ConvertMjpeg(Image&& in, Image& out);
	};
}

#endif
