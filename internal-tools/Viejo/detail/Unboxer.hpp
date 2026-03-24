/*
	Viejo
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

#ifndef Viejo_detail_Unboxer_hpp
#define Viejo_detail_Unboxer_hpp

namespace Mono
{
	class UnhandledObject;
	
	namespace detail
	{
		template <typename T>
		struct Unboxer;
		
		template <> struct Unboxer<bool>		{ template <typename Obj> static bool		UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<int8_t>		{ template <typename Obj> static int8_t		UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<int16_t>		{ template <typename Obj> static int16_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<int32_t>		{ template <typename Obj> static int32_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<int64_t>		{ template <typename Obj> static int64_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<uint8_t>		{ template <typename Obj> static uint8_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<uint16_t>	{ template <typename Obj> static uint16_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<uint32_t>	{ template <typename Obj> static uint32_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<uint64_t>	{ template <typename Obj> static uint64_t	UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<float>		{ template <typename Obj> static float		UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<double>		{ template <typename Obj> static double		UnboxAndCast(const Obj& obj); };
		template <> struct Unboxer<char16_t>	{ template <typename Obj> static char16_t	UnboxAndCast(const Obj& obj); };
	}
}

#include "Class.hpp"
#include "Object.hpp"

namespace Mono::detail
{
	template <typename Obj>
	inline bool Unboxer<bool>::UnboxAndCast(const Obj& obj)
	{
		// TODO: bad_unbox_cast/BadUnboxCast/bad_unbox/BadUnbox exception type
		
		if (obj.GetClass() == GetBooleanClass())
			return obj.template UnboxUnchecked<bool>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline int8_t Unboxer<int8_t>::UnboxAndCast(const Obj& obj)
	{
		if (obj.GetClass() == GetSByteClass())
			return obj.template UnboxUnchecked<int8_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline int16_t Unboxer<int16_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetSByteClass())
			return obj.template UnboxUnchecked<int8_t>();
		else if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetInt16Class())
			return obj.template UnboxUnchecked<int16_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline int32_t Unboxer<int32_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetSByteClass())
			return obj.template UnboxUnchecked<int8_t>();
		else if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetInt16Class())
			return obj.template UnboxUnchecked<int16_t>();
		else if (class_ == GetUInt16Class())
			return obj.template UnboxUnchecked<uint16_t>();
		else if (class_ == GetInt32Class())
			return obj.template UnboxUnchecked<int32_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline int64_t Unboxer<int64_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetSByteClass())
			return obj.template UnboxUnchecked<int8_t>();
		else if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetInt16Class())
			return obj.template UnboxUnchecked<int16_t>();
		else if (class_ == GetUInt16Class())
			return obj.template UnboxUnchecked<uint16_t>();
		else if (class_ == GetInt32Class())
			return obj.template UnboxUnchecked<int32_t>();
		else if (class_ == GetUInt32Class())
			return obj.template UnboxUnchecked<uint32_t>();
		else if (class_ == GetInt64Class())
			return obj.template UnboxUnchecked<int64_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline uint8_t Unboxer<uint8_t>::UnboxAndCast(const Obj& obj)
	{
		if (obj.GetClass() == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline uint16_t Unboxer<uint16_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetUInt16Class())
			return obj.template UnboxUnchecked<uint16_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline uint32_t Unboxer<uint32_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetUInt16Class())
			return obj.template UnboxUnchecked<uint16_t>();
		else if (class_ == GetUInt32Class())
			return obj.template UnboxUnchecked<uint32_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline uint64_t Unboxer<uint64_t>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		if (class_ == GetByteClass())
			return obj.template UnboxUnchecked<uint8_t>();
		else if (class_ == GetUInt16Class())
			return obj.template UnboxUnchecked<uint16_t>();
		else if (class_ == GetUInt32Class())
			return obj.template UnboxUnchecked<uint32_t>();
		else if (class_ == GetUInt64Class())
			return obj.template UnboxUnchecked<uint64_t>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline float Unboxer<float>::UnboxAndCast(const Obj& obj)
	{
		if (obj.GetClass() == GetSingleClass())
			return obj.template UnboxUnchecked<float>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline double Unboxer<double>::UnboxAndCast(const Obj& obj)
	{
		const auto class_ = obj.GetClass();
		
		// TODO: Allow some smaller integers to be cast.
		if (class_ == GetSingleClass())
			return obj.template UnboxUnchecked<float>();
		else if (class_ == GetDoubleClass())
			return obj.template UnboxUnchecked<double>();
		else
			throw std::bad_cast();
	}
	
	template <typename Obj>
	inline char16_t Unboxer<char16_t>::UnboxAndCast(const Obj& obj)
	{
		if (obj.GetClass() == GetCharClass())
			return obj.template UnboxUnchecked<char16_t>();
		else
			throw std::bad_cast();
	}
}

#endif
