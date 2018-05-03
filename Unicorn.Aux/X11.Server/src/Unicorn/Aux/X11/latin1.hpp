#ifndef Unicorn_Aux_X11_latin1_hpp
#define Unicorn_Aux_X11_latin1_hpp

#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class latin1
	{
		friend latin1 operator +(const latin1 &lhs, const latin1 &rhs);
		friend latin1 &operator +=(latin1 &lhs, const latin1 &rhs);

		public:
			latin1() = default;
			latin1(const latin1 &obj) = default;
			latin1(latin1 &&obj) = default;

			latin1(const Utils::Text::utf8 &u8);
			explicit latin1(const std::string &data);
			explicit latin1(std::string &&data);

			operator Utils::Text::utf8() const;

			latin1 &operator=(const latin1 &rhs) = default;
			latin1 &operator=(latin1 &&rhs) = default;

			char *data();
			const char *data() const;

			size_t size() const;
			void resize(size_t newSize);
		private:
			std::string mData;
	};

	inline latin1 operator +(const latin1 &lhs, const latin1 &rhs)
	{
		return latin1(lhs.mData + rhs.mData);
	}

	inline latin1 &operator +=(latin1 &lhs, const latin1 &rhs)
	{
		lhs.mData += rhs.mData;
		return lhs;
	}

	inline size_t latin1::size() const
	{
		return mData.size();
	}

	inline void latin1::resize(size_t newSize)
	{
		mData.resize(newSize);
	}

	inline char *latin1::data()
	{
		return mData.data();
	}

	inline const char *latin1::data() const
	{
		return mData.data();
	}
}
}
}

#endif
