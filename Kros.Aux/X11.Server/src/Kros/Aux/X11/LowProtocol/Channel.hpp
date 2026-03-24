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

#ifndef Kros_Aux_X11_LowProtocol_Channel_hpp
#define Kros_Aux_X11_LowProtocol_Channel_hpp

#include <functional>
#include <memory>
#include <string>

#include "Blob.hpp"

namespace Kros::Aux::X11::LowProtocol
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

#endif
