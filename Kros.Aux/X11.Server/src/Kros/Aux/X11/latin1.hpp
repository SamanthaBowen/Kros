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

#ifndef Kros_Aux_X11_latin1_hpp
#define Kros_Aux_X11_latin1_hpp

#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Aux::X11
{
	class latin1
	{
		friend latin1 operator +(const latin1 &lhs, const latin1 &rhs);
		friend latin1 &operator +=(latin1 &lhs, const latin1 &rhs);

		public:
			latin1() = default;
			latin1(const latin1 &obj) = default;
			latin1(latin1 &&obj) = default;

			template <size_t N>
			latin1(const char (&data)[N]) :
				mData(data)
			{
				// Verify that data is in the intersection of latin1 and utf8 (i.e. 7-bit ascii).

				for (size_t i = 0; i < N; ++i)
				{
					if (uint8_t(data[i]) > 0b0111'1111)
						throw std::invalid_argument("latin1 will only except 7-bit ASCII literals. Try the other constructors.");
				}
			}

			latin1(const Utils::Text::utf8 &u8);
			explicit latin1(const std::string &data);
			explicit latin1(std::string &&data);

			operator Utils::Text::utf8() const;

			bool operator ==(const latin1 &rhs) const;
			bool operator !=(const latin1 &rhs) const;

			latin1 &operator =(const latin1 &rhs) = default;
			latin1 &operator =(latin1 &&rhs) = default;

			size_t hash_code() const;

			char *data();
			const char *data() const;

			size_t length() const;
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

	inline bool latin1::operator ==(const latin1 &rhs) const
	{
		return mData == rhs.mData;
	}

	inline bool latin1::operator !=(const latin1 &rhs) const
	{
		return mData != rhs.mData;
	}

	inline size_t latin1::hash_code() const
	{
		return std::hash<std::string>()(mData);
	}

	inline size_t latin1::length() const
	{
		return mData.length();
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

namespace std
{
	template<>
	struct hash<Kros::Aux::X11::latin1>
	{
		std::size_t operator()(const Kros::Aux::X11::latin1 &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
