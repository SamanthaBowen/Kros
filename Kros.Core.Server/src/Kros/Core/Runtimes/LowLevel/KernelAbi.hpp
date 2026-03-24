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

#ifndef Kros_Core_Runtimes_LowLevel_KernelAbi_hpp
#define Kros_Core_Runtimes_LowLevel_KernelAbi_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Architecture.hpp"

namespace Kros::Core::LowLevel
{
	enum class KernelId :
		uint8_t
	{
		Wasi,
		Linux,
	};

	inline std::string to_string(KernelId obj)
	{
		switch (obj)
		{
			case KernelId::Wasi:
				return "wasi";
			case KernelId::Linux:
				return "linux";
		}

		throw std::invalid_argument("Invalid enum value.");
	}

	inline KernelId MakeKernelId(std::string_view str)
	{
		if (str == "wasi")
			return KernelId::Wasi;
		else if (str == "linux")
			return KernelId::Linux;
		else
			throw std::invalid_argument("Unknown enum value string.");
	}
	
	struct KernelAbi
	{
		Architecture Architecture;
		KernelId Kernel;
		
		constexpr bool operator ==(const KernelAbi& rhs) const;
		constexpr bool operator !=(const KernelAbi& rhs) const;

		constexpr size_t hash_code() const;
		
		constexpr enum Architecture GetUnderlyingAbi() const;
		constexpr bool IsSubsetOf(KernelAbi other) const;
		constexpr bool IsSubsetOf(enum Architecture other) const;
	};
	
	inline constexpr bool KernelAbi::operator ==(const KernelAbi& rhs) const
	{
		return
			(Architecture == rhs.Architecture) and
			(Kernel == rhs.Kernel);
	}
	
	inline constexpr bool KernelAbi::operator !=(const KernelAbi& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline constexpr size_t KernelAbi::hash_code() const
	{
		return Utils::combined_hash(Architecture, Kernel);
	}
	
	inline constexpr Architecture KernelAbi::GetUnderlyingAbi() const
	{
		return Architecture;
	}
	
	inline constexpr bool KernelAbi::IsSubsetOf(KernelAbi other) const
	{
		return
			Architecture == other.Architecture and
			Kernel == other.Kernel;
	}
	
	inline constexpr bool KernelAbi::IsSubsetOf(enum Architecture other) const
	{
		return Architecture == other;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::LowLevel::KernelAbi>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::KernelAbi& obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
