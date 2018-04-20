#ifndef Unicorn_Aux_X11_Protocol_MessageReader_hpp
#define Unicorn_Aux_X11_Protocol_MessageReader_hpp

#include <vector>
#include <boost/endian/conversion.hpp>
#include <Unicorn/Utils/array_proxy.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Message;

	class MessageReader
	{
		public:
			MessageReader(Message message, boost::endian::order endian);

			boost::endian::order GetEndian() const;
			void SetEndian(boost::endian::order endian);

			void Read(char &in);
			void Read(int8_t &in);
			void Read(int16_t &in);
			void Read(int32_t &in);
			void Read(int64_t &in);
			void Read(uint8_t &in);
			void Read(uint16_t &in);
			void Read(uint32_t &in);
			void Read(uint64_t &in);
			void Read(boost::endian::order &in);

			template <typename T, size_t N>
			void Read(T (&in)[N]);

			template <typename T>
			void Read(const Utils::array_proxy<T> &in);
		private:
			std::vector<char> mData;
			boost::endian::order mEndian;
			size_t mIndex;

			template <typename T>
			void to_native_inplace(T &x);

			template <typename T>
			void ReadImpl(T *result);

			void ReadImpl(size_t size, void *result);
	};

	inline boost::endian::order MessageReader::GetEndian() const
	{
		return mEndian;
	}

	inline void MessageReader::SetEndian(boost::endian::order endian)
	{
		mEndian = endian;
	}

	template <typename T, size_t N>
	void MessageReader::Read(T (&in)[N])
	{
		for (size_t i = 0; i < N; ++i)
			Read(in[i]);
	}

	template <typename T>
	void MessageReader::Read(const Utils::array_proxy<T> &in)
	{
		for (size_t i = 0; i < in.size(); ++i)
			Read(in[i]);
	}
}
}
}
}

#endif
