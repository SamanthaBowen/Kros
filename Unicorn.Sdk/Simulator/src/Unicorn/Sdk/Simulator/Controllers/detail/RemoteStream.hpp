#ifndef Unicorn_Sdk_Simulator_Controllers_detail_RemoteStream_hpp
#define Unicorn_Sdk_Simulator_Controllers_detail_RemoteStream_hpp

#include <vector>
#include <string>
#include <string_view>

#include <boost/asio/buffer.hpp>

namespace Unicorn::Sdk::Simulator::Controllers::detail
{
	template <typename Stream>
	inline size_t ReadLeb128(Stream &stream)
	{
		size_t value = 0;
		size_t n = 0;
		bool moreLeft = true;

		while (moreLeft)
		{
			uint8_t dataPart;

			stream.read_some(boost::asio::mutable_buffer(&dataPart, 1));
			value |= (dataPart & 0b0111'1111) << (n * 7);

			moreLeft = (dataPart & 0b1000'0000) > 0;
		}

		return value;
	}
	
	template <typename Stream>
	inline void WriteLeb128(Stream &stream, size_t value)
	{
		std::vector<uint8_t> data;
		data.reserve(4);
		
		do
		{
			uint8_t dataPart = (value & 0b0111'1111);
			value = value >> 7;

			if (value > 0)
				dataPart |= 0b1000'0000;

			data.push_back(dataPart);
		}
		while (value > 0);
		
		stream.write_some(boost::asio::const_buffer(data.data(), data.size()));
	}

	template <typename Stream>
	inline bool ReadBool(Stream &stream)
	{
		uint8_t value;

		stream.read_some(boost::asio::mutable_buffer(&value, sizeof(value)));

		return value;
	}
	
	template <typename Stream>
	inline void Write(Stream &stream, bool value)
	{
		uint8_t valueU8 = value ? 1 : 0;

		stream.write_some(boost::asio::const_buffer(&valueU8, sizeof(valueU8)));
	}
	
	template <typename Stream>
	inline std::string ReadString(Stream &stream)
	{
		std::string value(ReadLeb128(stream), '\0');
		stream.read_some(boost::asio::mutable_buffer(value.data(), value.length()));
		
		return value;
	}
	
	template <typename Stream>
	inline void Write(Stream &stream, std::string_view value)
	{
		WriteLeb128(stream, value.length());
		stream.write_some(boost::asio::const_buffer(value.data(), value.length()));
	}
	
	template <typename Stream, size_t N>
	inline void Write(Stream &stream, const char (&value)[N])
	{
		Write(stream, std::string_view(value));
	}
}

#endif
