#ifndef Unicorn_Aux_X11_Protocol_Blob_hpp
#define Unicorn_Aux_X11_Protocol_Blob_hpp

#include <array>
#include <vector>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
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
				constexpr size_t size() const;
				constexpr const char *data() const;
				constexpr char *data();
			private:
				std::array<char, Size> mData;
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
		constexpr size_t BlobImpl<Size>::size() const
		{
			return mData.size();
		}

		template <size_t Size>
		constexpr const char *BlobImpl<Size>::data() const
		{
			return mData.data();
		}

		template <size_t Size>
		constexpr char *BlobImpl<Size>::data()
		{
			return mData.data();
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
}
}
}

#endif
