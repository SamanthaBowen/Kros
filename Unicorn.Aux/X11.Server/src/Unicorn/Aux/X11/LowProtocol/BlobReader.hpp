#ifndef Unicorn_Aux_X11_LowProtocol_BlobReader_hpp
#define Unicorn_Aux_X11_LowProtocol_BlobReader_hpp

#include <vector>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/array_proxy.hpp>
#include <Unicorn/Utils/unique_any_ptr.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

#include "Unicorn/Aux/X11/Protocol/MajorOpcode.hpp"
#include "Unicorn/Aux/X11/Protocol/ResponseType.hpp"
#include "Unicorn/Aux/X11/ErrorCode.hpp"
#include "Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace LowProtocol
{
	class BlobReader
	{
		public:
			BlobReader(Blob<ArbitrarySize> blob, boost::endian::order endian);

			template <auto Size>
			BlobReader(const Blob<Size> &blob, boost::endian::order endian);

			boost::endian::order GetEndian() const;
			void SetEndian(boost::endian::order endian);

			void Read(bool &in);
			void Read(char &in);
			void Read(int8_t &in);
			void Read(int16_t &in);
			void Read(int32_t &in);
			void Read(int64_t &in);
			void Read(uint8_t &in);
			void Read(uint16_t &in);
			void Read(uint32_t &in);
			void Read(uint64_t &in);
			void Read(Graphics::Colors::Rgb<uint16_t> &in);
			void Read(Protocol::MajorOpcode &in);
			void Read(Protocol::ResponseType &in);
			void Read(ErrorCode &in);

			template <typename T, size_t N>
			void Read(T (&in)[N]);

			template <typename T>
			void Read(T *inData, size_t inSize);

			template <typename T>
			void Read(const Utils::array_proxy<T> &in);

			template <auto Size>
			void Read(detail::BlobImpl<Size> &blob);

			void Read(detail::BlobImpl<ArbitrarySize> &in, size_t inSize);

			template <size_t N>
			void ReadPad();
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

	template <typename T, size_t N>
	void BlobReader::Read(T (&in)[N])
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

	template <size_t N>
	void BlobReader::ReadPad()
	{
		char pad[N];
		ReadImpl(N, pad);
	}
}
}
}
}

#endif
