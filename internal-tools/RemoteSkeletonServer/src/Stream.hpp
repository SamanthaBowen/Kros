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

#ifndef Stream_Hpp
#define Stream_Hpp

#include <vector>
#include <string>
#include <string_view>

#include <boost/asio/buffer.hpp>

template <typename Stream>
size_t ReadLeb128(Stream &stream)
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
void WriteLeb128(Stream &stream, size_t value)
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
bool ReadBool(Stream &stream)
{
	uint8_t value;

	stream.read_some(boost::asio::mutable_buffer(&value, sizeof(value)));

	return value;
}

template <typename Stream>
void Write(Stream &stream, bool value)
{
	uint8_t valueU8 = value ? 1 : 0;

	stream.write_some(boost::asio::const_buffer(&valueU8, sizeof(valueU8)));
}

#if __cplusplus >= 201703L
	#ifndef KROS_USING_CPP_LEAST2017
	#define KROS_USING_CPP_LEAST2017
	#endif
#endif

template <typename Stream>
std::string ReadString(Stream &stream)
{
	#ifdef KROS_USING_CPP_LEAST2017
		std::string value(ReadLeb128(stream), '\0');
		stream.read_some(boost::asio::mutable_buffer(value.data(), value.size()));

		return value;
	#else
		std::vector<char> value(ReadLeb128(stream), '\0');
		stream.read_some(boost::asio::mutable_buffer(value.data(), value.size()));

		return std::string(value.begin(), value.end());
	#endif
}

#ifdef KROS_USING_CPP_LEAST2017
template <typename Stream>
void Write(Stream &stream, std::string_view value)
{
	WriteLeb128(stream, value.length());
	stream.write_some(boost::asio::const_buffer(value.data(), value.size()));
}
#else
template <typename Stream>
void Write(Stream &stream, const std::string &value)
{
	WriteLeb128(stream, value.length());
	stream.write_some(boost::asio::const_buffer(value.data(), value.size()));
}
#endif

#ifdef KROS_USING_CPP_LEAST2017
template <typename Stream, size_t N>
void Write(Stream &stream, const char (&value)[N])
{
	Write(stream, std::string_view(value));
}
#else
template <typename Stream, size_t N>
void Write(Stream &stream, const char (&value)[N])
{
	WriteLeb128(stream, N - 1);
	stream.write_some(boost::asio::const_buffer(value, N - 1));
}
#endif

#endif
