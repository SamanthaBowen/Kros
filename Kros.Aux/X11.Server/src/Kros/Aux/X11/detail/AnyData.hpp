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

#ifndef Kros_Aux_X11_detail_AnyData
#define Kros_Aux_X11_detail_AnyData

#include <variant>
#include <vector>

namespace Kros::Aux::X11::detail
{
	class AnyData
	{
		public:
			AnyData();
			AnyData(std::monostate obj, uint32_t size);
			AnyData(std::vector<uint8_t> &&obj);
			AnyData(std::vector<uint16_t> &&obj);
			AnyData(std::vector<uint32_t> &&obj);

			AnyData &operator =(std::vector<uint8_t> &&rhs);
			AnyData &operator =(std::vector<uint16_t> &&rhs);
			AnyData &operator =(std::vector<uint32_t> &&rhs);

			const void *data() const;
			uint32_t size() const;

			uint8_t element_bit_size() const;
		private:
			std::variant
			<
				uint32_t,
				std::vector<uint8_t>,
				std::vector<uint16_t>,
				std::vector<uint32_t>
			>
			mData;
	};

	inline AnyData::AnyData() :
		AnyData(std::monostate(), 0)
	{
	}

	inline AnyData::AnyData(std::monostate obj, uint32_t size) :
		mData(size)
	{
	}

	inline AnyData::AnyData(std::vector<uint8_t> &&obj) :
		mData(std::move(obj))
	{
	}

	inline AnyData::AnyData(std::vector<uint16_t> &&obj) :
		mData(std::move(obj))
	{
	}

	inline AnyData::AnyData(std::vector<uint32_t> &&obj) :
		mData(std::move(obj))
	{
	}

	inline AnyData &AnyData::operator =(std::vector<uint8_t> &&rhs)
	{
		mData = std::move(rhs);
		return *this;
	}

	inline AnyData &AnyData::operator =(std::vector<uint16_t> &&rhs)
	{
		mData = std::move(rhs);
		return *this;
	}

	inline AnyData &AnyData::operator =(std::vector<uint32_t> &&rhs)
	{
		mData = std::move(rhs);
		return *this;
	}

	inline const void *AnyData::data() const
	{
		if (std::holds_alternative<uint32_t>(mData))
			return nullptr;
		else if (std::holds_alternative<std::vector<uint8_t>>(mData))
			return std::get<std::vector<uint8_t>>(mData).data();
		else if (std::holds_alternative<std::vector<uint16_t>>(mData))
			return std::get<std::vector<uint16_t>>(mData).data();
		else if (std::holds_alternative<std::vector<uint32_t>>(mData))
			return std::get<std::vector<uint32_t>>(mData).data();
		else
			throw std::logic_error("Bad Variant");
	}

	inline uint32_t AnyData::size() const
	{
		if (std::holds_alternative<uint32_t>(mData))
			return std::get<uint32_t>(mData);
		else if (std::holds_alternative<std::vector<uint8_t>>(mData))
			return std::get<std::vector<uint8_t>>(mData).size();
		else if (std::holds_alternative<std::vector<uint16_t>>(mData))
			return std::get<std::vector<uint16_t>>(mData).size();
		else if (std::holds_alternative<std::vector<uint32_t>>(mData))
			return std::get<std::vector<uint32_t>>(mData).size();
		else
			throw std::logic_error("Bad Variant");
	}

	inline uint8_t AnyData::element_bit_size() const
	{
		if (std::holds_alternative<uint32_t>(mData))
			return 0;
		else if (std::holds_alternative<std::vector<uint8_t>>(mData))
			return 8;
		else if (std::holds_alternative<std::vector<uint16_t>>(mData))
			return 16;
		else if (std::holds_alternative<std::vector<uint32_t>>(mData))
			return 32;
		else
			throw std::logic_error("Bad Variant");
	}
}

#endif
