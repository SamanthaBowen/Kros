#ifndef Unicorn_Aux_X11_Protocol_MessageWriter_hpp
#define Unicorn_Aux_X11_Protocol_MessageWriter_hpp

#include <vector>
#include <boost/endian/conversion.hpp>
#include <Unicorn/Utils/array_proxy.hpp>

#include "Message.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class MessageWriter
	{
		public:
			MessageWriter(boost::endian::order endian);

			Message Build();

			void Write(char out);
			void Write(int8_t out);
			void Write(int16_t out);
			void Write(int32_t out);
			void Write(int64_t out);
			void Write(uint8_t out);
			void Write(uint16_t out);
			void Write(uint32_t out);
			void Write(uint64_t out);
			void Write(boost::endian::order out);

			template <typename T, size_t N>
			void Write(const T (&out)[N]);

			template <typename T>
			void Write(const Utils::array_view<T> &out);
		private:
			std::vector<char> mData;
			boost::endian::order mEndian;

			template <typename T>
			void to_channel_inplace(T &x);

			template <typename T>
			void WriteImpl(const T *result);

			void WriteImpl(size_t size, const void *result);
	};

	template <typename T, size_t N>
	void MessageWriter::Write(const T (&out)[N])
	{
		for (size_t i = 0; i < N; ++i)
			Write(out[i]);
	}

	template <typename T>
	void MessageWriter::Write(const Utils::array_view<T> &out)
	{
		for (size_t i = 0; i < out.size(); ++i)
			Write(out[i]);
	}
}
}
}
}

#endif
