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

#ifndef Kros_Core_Runtimes_LowLevel_Subarchitecture_hpp
#define Kros_Core_Runtimes_LowLevel_Subarchitecture_hpp

#include <string>

#include "Architecture.hpp"

namespace Kros::Core::LowLevel
{
	struct Wasm64Subarchitecture
	{
		constexpr bool operator ==(Wasm64Subarchitecture rhs) const;
		constexpr bool operator !=(Wasm64Subarchitecture rhs) const;
		
		constexpr size_t hash_code() const;
		
		constexpr bool IsSubsetOf(Wasm64Subarchitecture other) const;
	};
	
	struct Wasm32Subarchitecture
	{
		constexpr bool operator ==(Wasm32Subarchitecture rhs) const;
		constexpr bool operator !=(Wasm32Subarchitecture rhs) const;
		
		constexpr size_t hash_code() const;
		
		constexpr bool IsSubsetOf(Wasm32Subarchitecture other) const;
	};
	
	enum class X86_64Subarchitecture :
		uint8_t
	{
		V1	= 1,
		V2	= 2,
		V3	= 3,
		V4	= 4,
	};
	
	struct Subarchitecture :
		public
			std::variant
			<
				Wasm64Subarchitecture, Wasm32Subarchitecture,
				X86_64Subarchitecture
			>
	{
		public:
			inline constexpr Subarchitecture(std::variant<Wasm64Subarchitecture, Wasm32Subarchitecture, X86_64Subarchitecture> obj) :
				std::variant<Wasm64Subarchitecture, Wasm32Subarchitecture, X86_64Subarchitecture>(std::move(obj))
			{
			}

			inline constexpr Subarchitecture(Wasm64Subarchitecture obj) :
				std::variant<Wasm64Subarchitecture, Wasm32Subarchitecture, X86_64Subarchitecture>(std::move(obj))
			{
			}

			inline constexpr Subarchitecture(Wasm32Subarchitecture obj) :
				std::variant<Wasm64Subarchitecture, Wasm32Subarchitecture, X86_64Subarchitecture>(std::move(obj))
			{
			}

			inline constexpr Subarchitecture(X86_64Subarchitecture obj) :
				std::variant<Wasm64Subarchitecture, Wasm32Subarchitecture, X86_64Subarchitecture>(std::move(obj))
			{
			}

			constexpr Subarchitecture(Architecture underlyingAbi, std::string_view subarchitecture);

			std::string to_string() const;

			constexpr Architecture GetUnderlyingAbi() const;
			constexpr bool IsSubsetOf(Architecture other) const;
			constexpr bool IsSubsetOf(Subarchitecture other) const;
			
			constexpr Architecture GetArchitecture() const;
		private:
			static constexpr Subarchitecture Parse(Architecture underlyingAbi, std::string_view subarchitecture);
	};
	
	constexpr size_t Wasm64Subarchitecture::hash_code() const
	{
		return 0;
	}
	
	constexpr size_t Wasm32Subarchitecture::hash_code() const
	{
		return 0;
	}

	inline std::string to_string(Wasm64Subarchitecture obj)
	{
		return to_string(Architecture::Wasm64);
	}

	inline std::string to_string(Wasm32Subarchitecture obj)
	{
		return to_string(Architecture::Wasm32);
	}

	inline std::string to_string(X86_64Subarchitecture obj)
	{
		switch (obj)
		{
			case X86_64Subarchitecture::V1:
				return "x86_64-v1";
			case X86_64Subarchitecture::V2:
				return "x86_64-v2";
			case X86_64Subarchitecture::V3:
				return "x86_64-v3";
			case X86_64Subarchitecture::V4:
				return "x86_64-v4";
		}

		throw std::logic_error("Invalid enum value.");
	}

	inline constexpr bool Wasm64Subarchitecture::operator ==(Wasm64Subarchitecture rhs) const
	{
		return true;
	}
	
	inline constexpr bool Wasm32Subarchitecture::operator ==(Wasm32Subarchitecture rhs) const
	{
		return true;
	}
	
	inline constexpr bool Wasm64Subarchitecture::operator !=(Wasm64Subarchitecture rhs) const
	{
		return false;
	}
	
	inline constexpr bool Wasm32Subarchitecture::operator !=(Wasm32Subarchitecture rhs) const
	{
		return false;
	}
	
	inline constexpr bool Wasm64Subarchitecture::IsSubsetOf(Wasm64Subarchitecture other) const
	{
		return true;
	}
	
	inline constexpr bool Wasm32Subarchitecture::IsSubsetOf(Wasm32Subarchitecture other) const
	{
		return true;
	}
	
	inline constexpr Subarchitecture::Subarchitecture(Architecture underlyingAbi, std::string_view subarchitecture) :
		Subarchitecture(Parse(underlyingAbi, subarchitecture))
	{
	}

	inline constexpr Subarchitecture Subarchitecture::Parse(Architecture underlyingAbi, std::string_view subarchitecture)
	{
		switch (underlyingAbi)
		{
			case Architecture::Wasm64:
				return Wasm64Subarchitecture {};
			case Architecture::Wasm32:
				return Wasm32Subarchitecture {};
			case Architecture::X86_64:
				if (subarchitecture == "v1")
					return X86_64Subarchitecture::V1;
				else if (subarchitecture == "v2")
					return X86_64Subarchitecture::V2;
				else if (subarchitecture == "v3")
					return X86_64Subarchitecture::V3;
				else if (subarchitecture == "v4")
					return X86_64Subarchitecture::V4;
				else
					throw std::invalid_argument("Unknown Subarchitecture enum value string.");
		}

		throw std::invalid_argument("Invalid Architecture enum value.");
	}

	inline std::string Subarchitecture::to_string() const
	{
		return std::visit([](auto x) { return LowLevel::to_string(x); }, *this);
	}

	inline constexpr Architecture Subarchitecture::GetUnderlyingAbi() const
	{
		return GetArchitecture();
	}
	
	inline constexpr Architecture Subarchitecture::GetArchitecture() const
	{
		if (std::get_if<Wasm64Subarchitecture>(this))
			return Architecture::Wasm64;
		else if (std::get_if<Wasm32Subarchitecture>(this))
			return Architecture::Wasm32;
		else if (std::get_if<X86_64Subarchitecture>(this))
			return Architecture::X86_64;
		else
			throw std::logic_error("Invalid Value");
	}
	
	inline constexpr bool Subarchitecture::IsSubsetOf(Architecture other) const
	{
		return GetArchitecture() == other;
	}
	
	inline constexpr bool Subarchitecture::IsSubsetOf(Subarchitecture other) const
	{
		if (index() == other.index())
		{
			return
				std::visit
				(
					[&other](auto val)
					{
						using T = decltype(val);
						
						if constexpr (std::is_same_v<T, Wasm64Subarchitecture>)
							return val.IsSubsetOf(std::get<T>(other));
						else if constexpr (std::is_same_v<T, Wasm32Subarchitecture>)
							return val.IsSubsetOf(std::get<T>(other));
						else if constexpr (std::is_same_v<T, X86_64Subarchitecture>)
							return std::get<T>(other) <= val;
					},
					(
						const std::variant
						<
							Wasm64Subarchitecture, Wasm32Subarchitecture,
							X86_64Subarchitecture
						>&
					)
					(*this)
				);
		}
		else
			return false;
	}
}

namespace std
{
	template <> struct hash<Kros::Core::LowLevel::Wasm64Subarchitecture>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::Wasm64Subarchitecture& obj) { return obj.hash_code(); }
	};
	
	template <> struct hash<Kros::Core::LowLevel::Wasm32Subarchitecture>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::Wasm32Subarchitecture& obj) { return obj.hash_code(); }
	};
	
	template <>
	struct hash<Kros::Core::LowLevel::Subarchitecture>
	{
		inline size_t operator ()(const Kros::Core::LowLevel::Subarchitecture& obj)
		{
			return
				hash
				<
					std::variant
					<
						Kros::Core::LowLevel::Wasm64Subarchitecture, Kros::Core::LowLevel::Wasm32Subarchitecture,
						Kros::Core::LowLevel::X86_64Subarchitecture
					>
				>
				()
				(obj);
		}
	};
}

#endif
