#ifndef Unicorn_Aux_X11_Protocol_Channel_hpp
#define Unicorn_Aux_X11_Protocol_Channel_hpp

#include <functional>
#include <memory>
#include <string>

#include <boost/endian/conversion.hpp>

#include "List.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class SetupRequest;

	namespace Protocol
	{
		class Channel
		{
			public:
				Channel
				(
					std::function<void(void *buf, size_t size)> read,
					std::function<void(const void *buf, size_t size)> write
				);

				SetupRequest ReceiveSetup();
				void SendSetup(const SetupRequest &out);

				template <typename... In, typename F>
				void Receive(F &&getAdditionalBytes, std::unique_ptr<char[]> &extra, In &... in);

				template <typename... Out>
				void Send(size_t additionalBytes, const std::unique_ptr<char[]> &extra, const Out &... out);
			private:
				std::function<void(void *buf, size_t size)> mRead;
				std::function<void(const void *buf, size_t size)> mWrite;
				boost::endian::order mByteOrder;

				template <typename T>
				void to_native_inplace(T &x);

				template <typename T>
				void to_channel_inplace(T &x);

				void ReceiveBasic();

				template <typename In0, typename In1, typename... InR>
				void ReceiveBasic(In0 &in0, In1 &in1, InR &... inRemaining);

				void ReceiveAdditional(size_t &additonalBytesLeft);

				template <typename In0, typename In1, typename... InR>
				void ReceiveAdditional(size_t &additonalBytesLeft, In0 &in0, In1 &in1, InR &... inRemaining);

				void ReceiveExtra(size_t &additionalBytesLeft, std::unique_ptr<char[]> &extra);

				void SendBasic();

				template <typename Out0, typename Out1, typename... OutR>
				void SendBasic(const Out0 &out0, const Out1 &out1, const OutR &... outRemaining);

				void SendAdditional(size_t &additionalBytesLeft);

				template <typename Out0, typename Out1, typename... OutR>
				void SendAdditional(size_t &additionalBytesLeft, const Out0 &out0, const Out1 &out1, const OutR &... outRemaining);

				void SendExtra(size_t &additionalBytesLeft, const std::unique_ptr<char[]> &extra);

				void ReceiveBasic(char &in);
				void ReceiveBasic(int8_t &in);
				void ReceiveBasic(int16_t &in);
				void ReceiveBasic(int32_t &in);
				void ReceiveBasic(int64_t &in);
				void ReceiveBasic(uint8_t &in);
				void ReceiveBasic(uint16_t &in);
				void ReceiveBasic(uint32_t &in);
				void ReceiveBasic(uint64_t &in);
				void ReceiveBasic(boost::endian::order &in);

				void ReceiveAdditional(size_t &additionalBytesLeft, char &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, int8_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, int16_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, int32_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, int64_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, uint8_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, uint16_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, uint32_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, uint64_t &in);
				void ReceiveAdditional(size_t &additionalBytesLeft, boost::endian::order &in);

				template <typename T, size_t N>
				void ReceiveBasic(T (&in)[N]);

				template <typename T, size_t N>
				void ReceiveAdditional(size_t &additionalBytesLeft, T (&in)[N]);

				template <typename Container, typename LengthT>
				void ReceiveBasic(List<Container, LengthT> list);

				template <typename Container, typename LengthT>
				void ReceiveAdditional(size_t &additionalBytesLeft, List<Container, LengthT> list);

				void SendBasic(char out);
				void SendBasic(int8_t out);
				void SendBasic(int16_t out);
				void SendBasic(int32_t out);
				void SendBasic(int64_t out);
				void SendBasic(uint8_t out);
				void SendBasic(uint16_t out);
				void SendBasic(uint32_t out);
				void SendBasic(uint64_t out);
				void SendBasic(boost::endian::order out);

				void SendAdditional(size_t &additionalBytesLeft, char out);
				void SendAdditional(size_t &additionalBytesLeft, int8_t out);
				void SendAdditional(size_t &additionalBytesLeft, int16_t out);
				void SendAdditional(size_t &additionalBytesLeft, int32_t out);
				void SendAdditional(size_t &additionalBytesLeft, int64_t out);
				void SendAdditional(size_t &additionalBytesLeft, uint8_t out);
				void SendAdditional(size_t &additionalBytesLeft, uint16_t out);
				void SendAdditional(size_t &additionalBytesLeft, uint32_t out);
				void SendAdditional(size_t &additionalBytesLeft, uint64_t out);
				void SendAdditional(size_t &additionalBytesLeft, const std::string &out);
				void SendAdditional(size_t &additionalBytesLeft, boost::endian::order out);

				template <typename T, size_t N>
				void SendBasic(const T (&in)[N]);

				template <typename T, size_t N>
				void SendAdditional(size_t &additionalBytesLeft, const T (&in)[N]);

				template <typename Container, typename LengthT>
				void SendBasic(const List<Container, LengthT> list);

				template <typename Container, typename LengthT>
				void SendAdditional(size_t &additionalBytesLeft, const List<Container, LengthT> list);
		};

		template <typename... In, typename F>
		void Channel::Receive(F &&getAdditionalBytes, std::unique_ptr<char[]> &extra, In &...in)
		{
			ReceiveBasic(in...);

			size_t additionalBytesLeft = getAdditionalBytes();
			ReceiveAdditional(additionalBytesLeft, in...);
			ReceiveExtra(additionalBytesLeft, extra);
		}

		inline void Channel::ReceiveBasic()
		{
		}

		template <typename In0, typename In1, typename... InR>
		void Channel::ReceiveBasic(In0 &in0, In1 &in1, InR &... inRemaining)
		{
			ReceiveBasic(in0);
			ReceiveBasic(in1, inRemaining...);
		}

		inline void Channel::ReceiveAdditional(size_t &additonalBytesLeft)
		{
		}

		template <typename In0, typename In1, typename... InR>
		void Channel::ReceiveAdditional(size_t &additionalBytesLeft, In0 &in0, In1 &in1, InR &... inRemaining)
		{
			ReceiveAdditional(additionalBytesLeft, in0);
			ReceiveAdditional(additionalBytesLeft, in1, inRemaining...);
		}

		template <typename... Out>
		void Channel::Send(size_t additionalBytes, const std::unique_ptr<char[]> &extra, const Out &... out)
		{
			SendBasic<Out...>(out...);
			SendAdditional<Out...>(additionalBytes, out...);
			SendExtra(additionalBytes, extra);
		}

		inline void Channel::SendBasic()
		{
		}

		template <typename Out0, typename Out1, typename... OutR>
		void Channel::SendBasic(const Out0 &out0, const Out1 &out1, const OutR &... outRemaining)
		{
			SendBasic(out0);
			SendBasic(out1, outRemaining...);
		}

		inline void Channel::SendAdditional(size_t &additionalBytesLeft)
		{
		}

		template <typename Out0, typename Out1, typename... OutR>
		void Channel::SendAdditional(size_t &additionalBytesLeft, const Out0 &out0, const Out1 &out1, const OutR &... outRemaining)
		{
			SendAdditional(additionalBytesLeft, out0);
			SendAdditional(additionalBytesLeft, out1, outRemaining...);
		}

		template <typename T>
		inline void Channel::to_native_inplace(T &x)
		{
			boost::endian::conditional_reverse_inplace(x, mByteOrder, boost::endian::order::native);
		}

		template <typename T>
		inline void Channel::to_channel_inplace(T &x)
		{
			boost::endian::conditional_reverse_inplace(x, boost::endian::order::native, mByteOrder);
		}

		template <typename T, size_t N>
		void Channel::ReceiveBasic(T (&in)[N])
		{
			for (size_t i = 0; i < N; ++i)
				ReceiveBasic(in[i]);
		}

		template <typename T, size_t N>
		void Channel::ReceiveAdditional(size_t &additionalBytesRemaining, T (&in)[N])
		{
			for (size_t i = 0; i < N; ++i)
				ReceiveAdditional(additionalBytesRemaining, in[i]);
		}

		template <typename T, size_t N>
		void Channel::SendBasic(const T (&in)[N])
		{
			for (size_t i = 0; i < N; ++i)
				SendBasic(in[i]);
		}

		template <typename T, size_t N>
		void Channel::SendAdditional(size_t &additionalBytesRemaining, const T (&in)[N])
		{
			for (size_t i = 0; i < N; ++i)
				SendAdditional(additionalBytesRemaining, in[i]);
		}

		template <typename Container, typename LengthT>
		void Channel::ReceiveBasic(List<Container, LengthT> list)
		{
			LengthT length;
			ReceiveBasic(length);

			list.resize(length);
		}

		template <typename Container, typename LengthT>
		void Channel::ReceiveAdditional(size_t &additionalBytesLeft, List<Container, LengthT> list)
		{
			const auto length = list.size();

			for (size_t i = 0; i < length; ++i)
				ReceiveBasic(list[i]);

			additionalBytesLeft -= length * sizeof(list[0]);
		}

		template <typename Container, typename LengthT>
		void Channel::SendBasic(const List<Container, LengthT> list)
		{
			SendBasic(list.size());
		}

		template <typename Container, typename LengthT>
		void Channel::SendAdditional(size_t &additionalBytesLeft, const List<Container, LengthT> list)
		{
			const auto length = list.size();

			for (size_t i = 0; i < length; ++i)
				SendBasic(list[i]);

			additionalBytesLeft -= length * sizeof(list[0]);
		}
	}
}
}
}

#endif
