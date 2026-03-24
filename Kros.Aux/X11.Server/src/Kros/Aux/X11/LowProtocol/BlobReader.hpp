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

#ifndef Kros_Aux_X11_LowProtocol_BlobReader_hpp
#define Kros_Aux_X11_LowProtocol_BlobReader_hpp

#include <vector>
#include <boost/endian/conversion.hpp>

#include <Kros/Utils/array_proxy.hpp>
#include <Kros/Utils/unique_any_ptr.hpp>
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
	class BlobReader
	{
		public:
			BlobReader(Blob<ArbitrarySize> blob, boost::endian::order endian);

			template <auto Size>
			BlobReader(const Blob<Size> &blob, boost::endian::order endian);

			boost::endian::order GetEndian() const;
			void SetEndian(boost::endian::order endian);

			size_t GetBytesRead() const;
			size_t GetBytesLeft() const;
			size_t GetBytesTotal() const;

			void Read(bool &in);
			void Read(char &in);
			void Read(char16_t &in);
			void Read(int8_t &in);
			void Read(int16_t &in);
			void Read(int32_t &in);
			void Read(int64_t &in);
			void Read(uint8_t &in);
			void Read(uint16_t &in);
			void Read(uint32_t &in);
			void Read(uint64_t &in);
			void Read(Graphics::Colors::Rgb<uint16_t> &in);
			void Read(KeyCode &in);
			void Read(KeySymbol &in);
			void Read(Point &in);
			void Read(PointerButton &in);
			void Read(Size &in);
			void Read(X11::detail::Host &in);
			void Read(X11::detail::Pixel &in);
			void Read(X11::detail::PixelMask &in);
			void Read(X11::detail::Timestamp &in);
			void Read(Protocol::MajorOpcode &in);
			void Read(Protocol::ResponseType &in);
			void Read(ErrorCode &in);
			void Read(Protocol::Xkb::MinorOpcode &in);
			void Read(Protocol::Glx::MinorOpcode &in);
			void Read(Shapes::Arc &in);
			void Read(Shapes::Rectangle &in);
			void Read(Shapes::Segment &in);

			template <typename T, size_t N>
			void Read(T (&in)[N]);

			template <typename T, size_t N>
			void Read(std::array<T, N> &in);

			template <typename T>
			void Read(T *inData, size_t inSize);

			template <typename T>
			void Read(const Utils::array_proxy<T> &in);

			template <typename Mj, typename Mn>
			void Read(Version<Mj, Mn> &in);

			template <auto Size>
			void Read(detail::BlobImpl<Size> &blob);

			void Read(detail::BlobImpl<ArbitrarySize> &in, size_t inSize);

			void ReadPad(size_t size);
			void Align(size_t size);
		private:
			Blob<ArbitrarySize> mBlob;
			boost::endian::order mEndian;
			size_t mIndex;

			template <typename T>
			void to_native_inplace(T &x);

			template <typename T>
			void ReadImpl(T *result);

			void ReadImpl(size_t size, void *result);
	};

	inline BlobReader::BlobReader(Blob<ArbitrarySize> blob, boost::endian::order endian) :
		mBlob(std::move(blob)),
		mEndian(endian),
		mIndex(0)
	{
	}

	template <auto Size>
	BlobReader::BlobReader(const Blob<Size> &blob, boost::endian::order endian) :
		BlobReader(Blob<ArbitrarySize>(blob), endian)
	{
	}

	inline boost::endian::order BlobReader::GetEndian() const
	{
		return mEndian;
	}

	inline void BlobReader::SetEndian(boost::endian::order endian)
	{
		mEndian = endian;
	}

	inline size_t BlobReader::GetBytesRead() const
	{
		return mIndex;
	}

	inline size_t BlobReader::GetBytesLeft() const
	{
		return GetBytesTotal() - GetBytesRead();
	}

	inline size_t BlobReader::GetBytesTotal() const
	{
		return mBlob.size();
	}

	template <typename T, size_t N>
	void BlobReader::Read(T (&in)[N])
	{
		for (size_t i = 0; i < N; ++i)
			Read(in[i]);
	}

	template <typename T, size_t N>
	void BlobReader::Read(std::array<T, N> &in)
	{
		for (size_t i = 0; i < N; ++i)
			Read(in[i]);
	}

	template <typename T>
	void BlobReader::Read(T *inData, size_t inSize)
	{
		for (size_t i = 0; i < inSize; ++i)
			Read(inData[i]);
	}

	template <typename T>
	void BlobReader::Read(const Utils::array_proxy<T> &in)
	{
		for (size_t i = 0; i < in.size(); ++i)
			Read(in[i]);
	}

	template <typename Mj, typename Mn>
	inline void BlobReader::Read(Version<Mj, Mn> &in)
	{
		Read(in.Major);
		Read(in.Minor);
	}

	template <auto Size>
	void BlobReader::Read(detail::BlobImpl<Size> &blob)
	{
		ReadImpl(blob.size(), blob.data());
	}

	inline void BlobReader::Read(detail::BlobImpl<ArbitrarySize> &in, size_t inSize)
	{
		std::vector<char> inVec;
		inVec.resize(inSize);

		ReadImpl(inVec.size(), inVec.data());
		in = detail::BlobImpl<ArbitrarySize>(inVec);
	}

	inline void BlobReader::ReadPad(size_t size)
	{
		std::unique_ptr<char[]> pad(new char[size]);
		ReadImpl(size, pad.get());
	}

	inline void BlobReader::Align(size_t size)
	{
		ReadPad(size*Utils::Math::divide_round_away_from_zero(mIndex, size) - mIndex);
	}
}

#endif
