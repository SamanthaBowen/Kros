#ifndef Unicorn_Aux_X11_LowProtocol_Channel_hpp
#define Unicorn_Aux_X11_LowProtocol_Channel_hpp

#include <functional>
#include <memory>
#include <string>

#include "Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace LowProtocol
{
	class Channel
	{
		public:
			Channel
			(
				std::function<bool(void *buf, size_t size)> tryRead,
				std::function<void(const void *buf, size_t size)> write
			);

			Blob<ArbitrarySize> Receive(size_t messageSize);
			bool TryReceive(size_t messageSize, Blob<ArbitrarySize> &out);
			void Send(const Blob<ArbitrarySize> &blob);

			template <size_t Size>
			Blob<Size> Receive();

			template <size_t Size>
			bool TryReceive(detail::BlobImpl<Size> &out);
		private:
			std::function<bool(void *buf, size_t size)> mTryRead;
			std::function<void(const void *buf, size_t size)> mWrite;
	};

	template <size_t Size>
	Blob<Size> Channel::Receive()
	{
		Blob<Size> blob;

		while (!mTryRead(blob.data(), Size))
			;

		return blob;
	}

	template <size_t Size>
	bool Channel::TryReceive(detail::BlobImpl<Size> &out)
	{
		if (mTryRead(out.data(), Size))
			return true;
		else
			return false;
	}
}
}
}
}

#endif
