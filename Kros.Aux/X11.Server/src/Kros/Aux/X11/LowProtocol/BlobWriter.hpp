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

#ifndef Kros_Aux_X11_LowProtocol_BlobWriter_hpp
#define Kros_Aux_X11_LowProtocol_BlobWriter_hpp

#include <vector>
#include <boost/endian/conversion.hpp>

#include <Kros/Utils/array_proxy.hpp>
#include <Kros/Utils/Math/Functions.hpp>

#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Kros/Aux/X11/KeyCode.hpp"
#include "Kros/Aux/X11/KeySymbol.hpp"
#include "Kros/Aux/X11/Point.hpp"
#include "Kros/Aux/X11/PointerButton.hpp"
#include "Kros/Aux/X11/Size.hpp"
#include "Kros/Aux/X11/Version.hpp"

#include "Kros/Aux/X11/detail/Host.hpp"
#include "Kros/Aux/X11/detail/Pixel.hpp"
#include "Kros/Aux/X11/detail/PixelMask.hpp"
#include "Kros/Aux/X11/detail/Timestamp.hpp"

#include "Kros/Aux/X11/Protocol/MajorOpcode.hpp"
#include "Kros/Aux/X11/Protocol/ResponseType.hpp"
#include "Kros/Aux/X11/ErrorCode.hpp"
#include "Kros/Aux/X11/Protocol/Xkb/MinorOpcode.hpp"
#include "Kros/Aux/X11/Protocol/Glx/MinorOpcode.hpp"

#include "Kros/Aux/X11/Shapes/Arc.hpp"
#include "Kros/Aux/X11/Shapes/Rectangle.hpp"
#include "Kros/Aux/X11/Shapes/Segment.hpp"

#include "Blob.hpp"

namespace Kros::Aux::X11::LowProtocol
{
	class BlobWriter
	{
		public:
			BlobWriter(boost::endian::order endian);

			Blob<ArbitrarySize> Build();

			template <size_t Size>
			Blob<Size> Build();

			size_t GetBytesWritten() const;

			void Write(bool out);
			void Write(char out);
			void Write(char16_t out);
			void Write(int8_t out);
			void Write(int16_t out);
			void Write(int32_t out);
			void Write(int64_t out);
			void Write(uint8_t out);
			void Write(uint16_t out);
			void Write(uint32_t out);
			void Write(uint64_t out);
			void Write(const Graphics::Colors::Rgb<uint16_t> &out);
			void Write(KeyCode out);
			void Write(KeySymbol out);
			void Write(Point out);
			void Write(PointerButton out);
			void Write(Size out);
			void Write(const X11::detail::Host &out);
			void Write(X11::detail::Pixel out);
			void Write(X11::detail::PixelMask out);
			void Write(X11::detail::Timestamp out);
			void Write(Protocol::MajorOpcode out);
			void Write(Protocol::ResponseType out);
			void Write(ErrorCode out);
			void Write(Protocol::Xkb::MinorOpcode out);
			void Write(Protocol::Glx::MinorOpcode out);
			void Write(Shapes::Arc out);
			void Write(Shapes::Rectangle out);
			void Write(Shapes::Segment out);

			template <typename T, size_t N>
			void Write(const T (&out)[N]);

			template <typename T, size_t N>
			void Write(const std::array<T, N> &out);

			template <typename T>
			void Write(const T *outData, size_t outSize);

			template <typename T>
			void Write(const Utils::array_view<T> &out);

			template <typename Mj, typename Mn>
			void Write(Version<Mj, Mn> out);

			template <auto Size>
			void Write(const detail::BlobImpl<Size> &blob);

			void WritePad(size_t size);
			void Align(size_t size);
		private:
			std::vector<char> mData;
			boost::endian::order mEndian;

			template <typename T>
			void to_channel_inplace(T &x);

			template <typename T>
			void WriteImpl(const T *result);

			void WriteImpl(size_t size, const void *result);
	};

	template <size_t Size>
	Blob<Size> BlobWriter::Build()
	{
		if (Size != mData.size())
			throw std::logic_error("Written data is not the same size as target Blob.");

		Blob<Size> blob;

		for (size_t i = 0; i < Size; ++i)
			blob.data()[i] = mData[i];

		return blob;
	}

	inline size_t BlobWriter::GetBytesWritten() const
	{
		return mData.size();
	}

	template <typename T, size_t N>
	void BlobWriter::Write(const T (&out)[N])
	{
		for (size_t i = 0; i < N; ++i)
			Write(out[i]);
	}

	template <typename T, size_t N>
	void BlobWriter::Write(const std::array<T, N> &out)
	{
		for (size_t i = 0; i < N; ++i)
			Write(out[i]);
	}

	template <typename T>
	void BlobWriter::Write(const T *outData, size_t outSize)
	{
		for (size_t i = 0; i < outSize; ++i)
			Write(outData[i]);
	}

	template <typename T>
	void BlobWriter::Write(const Utils::array_view<T> &out)
	{
		for (size_t i = 0; i < out.size(); ++i)
			Write(out[i]);
	}

	template <typename Mj, typename Mn>
	inline void BlobWriter::Write(Version<Mj, Mn> out)
	{
		Write(out.Major);
		Write(out.Minor);
	}

	template <auto Size>
	void BlobWriter::Write(const detail::BlobImpl<Size> &blob)
	{
		WriteImpl(blob.size(), blob.data());
	}

	inline void BlobWriter::WritePad(size_t size)
	{
		mData.resize(mData.size() + size);
	}

	inline void BlobWriter::Align(size_t size)
	{
		mData.resize(size*Utils::Math::divide_round_away_from_zero(mData.size(), size));
	}
}

#endif
