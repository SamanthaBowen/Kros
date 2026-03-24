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

#ifndef Kros_Core_Version_hpp
#define Kros_Core_Version_hpp

#include <vector>
#include <Kros/Utils/Hash/hash.hpp>

#include "Branch.hpp"

namespace Kros::Core
{
	struct VersionComponent :
		public std::variant<uint32_t, Branch>
	{
		VersionComponent(std::variant<uint32_t, Branch> other);
		constexpr VersionComponent(uint32_t other);
		VersionComponent(Branch other);
		constexpr VersionComponent(ReleaseStage other);
		
		bool operator <(const VersionComponent& rhs) const;
		bool operator <=(const VersionComponent& rhs) const;
		
		size_t hash_code() const;
	};
	
	struct Version
	{
		std::vector<VersionComponent> Components;
		
		Version(const Version& other) = default;
		Version(Version& other) = default;
		Version(Version&& other) = default;

		Version(std::vector<VersionComponent> components);
		
		template <typename... C>
		Version(C&&... components);
		
		Version& operator =(const Version& rhs) = default;
		Version& operator =(Version&& rhs) = default;
		
		bool operator ==(const Version& rhs) const;
		bool operator !=(const Version& rhs) const;
		bool operator <(const Version& rhs) const;
		bool operator <=(const Version& rhs) const;
		
		size_t hash_code() const;
	};
	
	inline VersionComponent::VersionComponent(std::variant<uint32_t, Branch> other) :
		std::variant<uint32_t, Branch>(std::move(other))
	{
	}
	
	inline constexpr VersionComponent::VersionComponent(uint32_t other) :
		std::variant<uint32_t, Branch>(other)
	{
	}
	
	inline VersionComponent::VersionComponent(Branch other) :
		std::variant<uint32_t, Branch>(std::move(other))
	{
	}

	inline constexpr VersionComponent::VersionComponent(ReleaseStage other) :
		std::variant<uint32_t, Branch>(std::move(other))
	{
	}
	
	inline bool VersionComponent::operator <(const VersionComponent& rhs) const
	{
		if (const auto number = std::get_if<uint32_t>(this))
		{
			if (const auto numberRhs = std::get_if<uint32_t>(&rhs))
				return *number < *numberRhs;
			else
				return *number <= 0;
		}
		else
		{
			const auto& branch = std::get<Branch>(*this);
			
			if (const auto numberRhs = std::get_if<uint32_t>(&rhs))
				return 0 < *numberRhs;
			else
				return branch < std::get<Branch>(rhs);
		}
	}
	
	inline bool VersionComponent::operator <=(const VersionComponent& rhs) const
	{
		if (const auto number = std::get_if<uint32_t>(this))
		{
			if (const auto numberRhs = std::get_if<uint32_t>(&rhs))
				return *number <= *numberRhs;
			else
				return *number <= 0;
		}
		else
		{
			const auto& branch = std::get<Branch>(*this);
			
			if (const auto numberRhs = std::get_if<uint32_t>(&rhs))
				return 0 < *numberRhs;
			else
				return branch <= std::get<Branch>(rhs);
		}
	}
	
	inline size_t VersionComponent::hash_code() const
	{
		return std::hash<std::variant<uint32_t, Branch>>()(*this);
	}
	
	inline Version::Version(std::vector<VersionComponent> components) :
		Components(std::move(components))
	{
	}

	template <typename... C>
	inline Version::Version(C&&... components) :
		Components({ VersionComponent(std::forward<C>(components))... })
	{
	}
	
	inline bool Version::operator ==(const Version& rhs) const
	{
		return Components == rhs.Components;
	}
	
	inline bool Version::operator !=(const Version& rhs) const
	{
		return Components != rhs.Components;
	}
	
	inline bool Version::operator <(const Version& rhs) const
	{
		return Components < rhs.Components;
	}
	
	inline bool Version::operator <=(const Version& rhs) const
	{
		return Components <= rhs.Components;
	}
	
	inline size_t Version::hash_code() const
	{
		return Utils::collection_hash(Components);
	}
}

#include "Kros/Core/detail/symbols.hpp"
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<VersionComponent>
	{
		inline static const std::variant<uint32_t, Branch>& GetObjectCastableValue(const VersionComponent& val)
		{
			return val;
		}

		inline static VersionComponent GetFromObjectCastableValue(std::variant<uint32_t, Branch> val)
		{
			return val;
		}
	};

	template <>
	struct SymbolicTraits<Version> :
		GeneratedDataClassSymbolicTraits
		<
			Version,
			SymbolicTypeExportTraits<detail::symbols::Version::symbol>,
			SymbolicTypeImportTraits<detail::symbols::Version::value>,
			SymbolicCanonicalFieldTraits<[]() { return Subsymbol(detail::symbols::Version::symbol(), "Components"); }, &Version::Components>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Version>
	{
		inline size_t operator ()(const Kros::Core::Version& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
