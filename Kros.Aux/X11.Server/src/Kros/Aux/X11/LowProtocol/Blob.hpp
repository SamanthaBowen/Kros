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

#ifndef Kros_Aux_X11_LowProtocol_Blob_hpp
#define Kros_Aux_X11_LowProtocol_Blob_hpp

#include <array>
#include <vector>

namespace Kros::Aux::X11::LowProtocol
{
	enum ArbitrarySizeType
	{
		ArbitrarySize = -1,
	};

	namespace detail
	{
		constexpr ArbitrarySizeType Simplify(ArbitrarySizeType size)
		{
			return size;
		}

		template <typename T>
		constexpr size_t Simplify(T size)
		{
			return size;
		}

		template <auto Size>
		class BlobImpl;

		template <size_t Size>
		class BlobImpl<Size>
		{
			public:
				BlobImpl();
				BlobImpl(const BlobImpl &obj);
				BlobImpl(BlobImpl &&obj);

				BlobImpl(BlobImpl<ArbitrarySize> &&obj);

				BlobImpl &operator =(const BlobImpl &rhs);
				BlobImpl &operator =(BlobImpl &&rhs);

				constexpr size_t size() const;
				const char *data() const;
				char *data();
			private:
				std::unique_ptr<std::array<char, Size>> mData;
		};

		template <>
		class BlobImpl<ArbitrarySize>
		{
			public:
				BlobImpl() = default;
				BlobImpl(std::vector<char> data);

				template <size_t Size>
				BlobImpl(const BlobImpl<Size> &obj);

				operator std::vector<char> &&() &&;

				size_t size() const;
				const char *data() const;
				char *data();
			private:
				std::vector<char> mData;
		};

		template <size_t Size>
		BlobImpl<Size>::BlobImpl() :
			mData(std::make_unique<std::array<char, Size>>())
		{
		}

		template <size_t Size>
		BlobImpl<Size>::BlobImpl(const BlobImpl<Size> &obj) :
			mData(std::make_unique<std::array<char, Size>>(*obj.mData))
		{
		}

		template <size_t Size>
		BlobImpl<Size>::BlobImpl(BlobImpl<Size> &&obj) :
			mData(std::move(obj.mData))
		{
		}

		template <size_t Size>
		BlobImpl<Size>::BlobImpl(BlobImpl<ArbitrarySize> &&obj) :
			mData(std::make_unique<std::array<char, Size>>())
		{
			if (obj.size() <  Size)
				throw std::logic_error("Arbitrary blob not big enough.");

			std::copy(obj.data(), obj.data() + Size, mData->data());
		}

		template <size_t Size>
		BlobImpl<Size> &BlobImpl<Size>::operator =(const BlobImpl<Size> &rhs)
		{
			mData = std::make_unique<std::array<char, Size>>(*rhs.mData);
			return *this;
		}

		template <size_t Size>
		BlobImpl<Size> &BlobImpl<Size>::operator =(BlobImpl<Size> &&rhs)
		{
			mData.swap(rhs.mData);
			return *this;
		}

		template <size_t Size>
		constexpr size_t BlobImpl<Size>::size() const
		{
			return Size;
		}

		template <size_t Size>
		const char *BlobImpl<Size>::data() const
		{
			return mData->data();
		}

		template <size_t Size>
		char *BlobImpl<Size>::data()
		{
			return mData->data();
		}

		inline BlobImpl<ArbitrarySize>::BlobImpl(std::vector<char> data) :
			mData(std::move(data))
		{
		}

		template <size_t Size>
		BlobImpl<ArbitrarySize>::BlobImpl(const BlobImpl<Size> &obj) :
			mData(obj.data(), obj.data() + obj.size())
		{
		}

		inline BlobImpl<ArbitrarySize>::operator std::vector<char> &&() &&
		{
			return std::move(mData);
		}

		inline size_t BlobImpl<ArbitrarySize>::size() const
		{
			return mData.size();
		}

		inline const char *BlobImpl<ArbitrarySize>::data() const
		{
			return mData.data();
		}

		inline char *BlobImpl<ArbitrarySize>::data()
		{
			return mData.data();
		}
	}

	template <auto Size>
	using Blob = detail::BlobImpl<detail::Simplify(Size)>;
}

#endif
