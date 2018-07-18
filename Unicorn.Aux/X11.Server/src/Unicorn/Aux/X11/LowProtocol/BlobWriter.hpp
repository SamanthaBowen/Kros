#ifndef Unicorn_Aux_X11_LowProtocol_BlobWriter_hpp
#define Unicorn_Aux_X11_LowProtocol_BlobWriter_hpp

#include <vector>
#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/array_proxy.hpp>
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
	class BlobWriter
	{
		public:
			BlobWriter(boost::endian::order endian);

			Blob<ArbitrarySize> Build();

			template <size_t Size>
			Blob<Size> Build();

			void Write(char out);
			void Write(int8_t out);
			void Write(int16_t out);
			void Write(int32_t out);
			void Write(int64_t out);
			void Write(uint8_t out);
			void Write(uint16_t out);
			void Write(uint32_t out);
			void Write(uint64_t out);
			void Write(const Graphics::Colors::Rgb<uint16_t> &out);
			void Write(Protocol::MajorOpcode out);
			void Write(Protocol::ResponseType out);
			void Write(ErrorCode out);

			template <typename T, size_t N>
			void Write(const T (&out)[N]);

			template <typename T>
			void Write(const Utils::array_view<T> &out);

			template <auto Size>
			void Write(const detail::BlobImpl<Size> &blob);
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

	template <typename T, size_t N>
	void BlobWriter::Write(const T (&out)[N])
	{
		for (size_t i = 0; i < N; ++i)
			Write(out[i]);
	}

	template <typename T>
	void BlobWriter::Write(const Utils::array_view<T> &out)
	{
		for (size_t i = 0; i < out.size(); ++i)
			Write(out[i]);
	}

	template <auto Size>
	void BlobWriter::Write(const detail::BlobImpl<Size> &blob)
	{
		WriteImpl(blob.size(), blob.data());
	}
}
}
}
}

#endif
