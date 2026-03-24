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

#ifndef Kros_Core_Runtimes_LowLevel_Abi_hpp
#define Kros_Core_Runtimes_LowLevel_Abi_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Subarchitecture.hpp"
#include "KernelAbi.hpp"
#include "RuntimeAbi.hpp"
#include "CCpp/CAbi.hpp"
#include "CCpp/CppAbi.hpp"

namespace Kros::Core::LowLevel
{
	class Abi;
	
	Abi operator &(const Abi& lhs, const Abi& rhs);
	
	class Abi
	{
		friend Abi LowLevel::operator &(const Abi& lhs, const Abi& rhs);
		
		public:
			static const Abi Any;
			
			constexpr Abi() = default;
			Abi(Utils::Text::utf8_view hyphenatedTuple);
			constexpr Abi(Architecture architecture);
			constexpr Abi(Subarchitecture subarchitecture);
			constexpr Abi(KernelAbi kernelAbi);
			constexpr Abi(RuntimeAbi runtimeAbi);
			constexpr Abi(CCpp::CAbi cAbi);
			constexpr Abi(CCpp::CppAbi cppAbi);
			
			bool operator ==(const Abi& other) const;
			bool operator !=(const Abi& other) const;
			
			size_t hash_code() const;
			
			bool IsSubsetOf(const Abi& other) const;
			
			Utils::Text::utf8 GetHyphenatedTuple() const;

			constexpr std::optional<Architecture> GetArchitecture() const;
			constexpr std::optional<Subarchitecture> GetSubarchitecture() const;
			constexpr std::optional<KernelAbi> GetKernelAbi() const;
			constexpr std::optional<RuntimeAbi> GetRuntimeAbi() const;
			
			constexpr std::optional<CCpp::CAbi> GetCAbi() const;
			constexpr std::optional<CCpp::CppAbi> GetCppAbi() const;
		private:
			std::optional<Architecture> mArchitecture;
			std::optional<Subarchitecture> mSubarchitecture;
			std::optional<KernelAbi> mKernel;
			std::optional<RuntimeAbi> mRuntime;
			std::optional<CCpp::CAbi> mC;
			std::optional<CCpp::CppAbi> mCpp;
	};
	
	inline Abi operator &(const Abi& lhs, const Abi& rhs)
	{
		Abi result;
		
		if ((lhs.mArchitecture and rhs.mArchitecture) and (*lhs.mArchitecture != *rhs.mArchitecture))
			throw std::logic_error("Conflicting Architecture");
		if ((lhs.mSubarchitecture and rhs.mSubarchitecture) and (*lhs.mSubarchitecture != *rhs.mSubarchitecture))
			throw std::logic_error("Conflicting Subarchitecture");
		if ((lhs.mKernel and rhs.mKernel) and (*lhs.mKernel != *rhs.mKernel))
			throw std::logic_error("Conflicting Kernel ABI");
		if ((lhs.mRuntime and rhs.mRuntime) and (*lhs.mRuntime != *rhs.mRuntime))
			throw std::logic_error("Conflicting Runtime ABI");
		
		result.mArchitecture = lhs.mArchitecture ? lhs.mArchitecture : rhs.mArchitecture;
		result.mSubarchitecture = lhs.mSubarchitecture ? lhs.mSubarchitecture : rhs.mSubarchitecture;
		if (result.mSubarchitecture and !result.mSubarchitecture->IsSubsetOf(result.mArchitecture.value()))
			throw std::logic_error("Given Subarchitecture is not a subset of the given Architecture");
		result.mKernel = lhs.mKernel ? lhs.mKernel : rhs.mKernel;
		if (result.mKernel and !result.mKernel->IsSubsetOf(result.mArchitecture.value()))
			throw std::logic_error("Given Kernel ABI is not a subset of the given Subarchitecture");
		result.mRuntime = lhs.mRuntime ? lhs.mRuntime : rhs.mRuntime;
		if (result.mRuntime and !result.mRuntime->IsSubsetOf(result.mArchitecture.value()))
			throw std::logic_error("Given Runtime ABI is not a subset of the given Subarchitecture");
		
		result.mC = lhs.mC ? (rhs.mC ? (*lhs.mC & *rhs.mC) : *lhs.mC) : rhs.mC;
		if (result.mC and !result.mC->IsSubsetOf(result.mRuntime.value()))
			throw std::logic_error("Given C ABI is not a subset of the given Runtime ABI");
		result.mCpp = lhs.mCpp ? (rhs.mCpp ? (*lhs.mCpp & *rhs.mCpp) : *lhs.mCpp) : rhs.mCpp;
		if (result.mCpp and !result.mCpp->IsSubsetOf(result.mC->GetLanguageAbi()))
			throw std::logic_error("Given C++ ABI is not a subset of the given C ABI");
		
		return result;
	}
	
	inline constexpr const Abi Abi::Any = Abi();
	
	inline constexpr Abi::Abi(Architecture architecture) :
		mArchitecture(architecture)
	{
	}
	
	inline constexpr Abi::Abi(Subarchitecture subarchitecture) :
		mArchitecture(subarchitecture.GetUnderlyingAbi()),
		mSubarchitecture(subarchitecture)
	{
	}
	
	inline constexpr Abi::Abi(KernelAbi kernelAbi) :
		mArchitecture(kernelAbi.GetUnderlyingAbi()),
		mKernel(kernelAbi)
	{
	}
	
	inline constexpr Abi::Abi(RuntimeAbi runtimeAbi) :
		mArchitecture(runtimeAbi.GetUnderlyingAbi()),
		mRuntime(runtimeAbi)
	{
	}
	
	inline constexpr Abi::Abi(CCpp::CAbi cAbi) :
		mRuntime(cAbi.GetUnderlyingAbi()),
		mC(cAbi)
	{
	}
	
	inline constexpr Abi::Abi(CCpp::CppAbi cppAbi) :
		mRuntime(cppAbi.GetUnderlyingAbi().GetUnderlyingAbi()),
		mC(cppAbi.GetUnderlyingAbi()),
		mCpp(cppAbi)
	{
	}
	
	inline bool Abi::operator ==(const Abi& other) const
	{
		return
			(mArchitecture == other.mArchitecture) and
			(mSubarchitecture == other.mSubarchitecture) and
			(mKernel == other.mKernel) and
			(mRuntime == other.mRuntime) and
			(mC == other.mC) and
			(mCpp == other.mCpp);
	}
	
	inline bool Abi::operator !=(const Abi& other) const
	{
		return !(*this == other);
	}
	
	inline size_t Abi::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mArchitecture, mSubarchitecture, mKernel, mRuntime, mC, mCpp
			);
	}
	
	inline bool Abi::IsSubsetOf(const Abi& other) const
	{
		return
			(other.mArchitecture ? (mArchitecture ? (mArchitecture == *other.mArchitecture) : false) : true) and
			(other.mSubarchitecture ? (mSubarchitecture ? mSubarchitecture->IsSubsetOf(*other.mSubarchitecture) : false) : true) and
			(other.mKernel ? (mKernel ? mKernel->IsSubsetOf(*other.mKernel) : false) : true) and
			(other.mRuntime ? (mRuntime ? mRuntime->IsSubsetOf(*other.mRuntime) : false) : true) and
			(other.mC ? (mKernel ? mC->IsSubsetOf(*other.mC) : false) : true) and
			(other.mCpp ? (mCpp ? mCpp->IsSubsetOf(*other.mCpp) : false) : true);
	}
	
	inline constexpr std::optional<Architecture> Abi::GetArchitecture() const
	{
		return mArchitecture;
	}
	
	inline constexpr std::optional<Subarchitecture> Abi::GetSubarchitecture() const
	{
		return mSubarchitecture;
	}

	inline constexpr std::optional<KernelAbi> Abi::GetKernelAbi() const
	{
		return mKernel;
	}

	inline constexpr std::optional<RuntimeAbi> Abi::GetRuntimeAbi() const
	{
		return mRuntime;
	}

	inline constexpr std::optional<CCpp::CAbi> Abi::GetCAbi() const
	{
		return mC;
	}

	inline constexpr std::optional<CCpp::CppAbi> Abi::GetCppAbi() const
	{
		return mCpp;
	}
};

#include "Kros/Core/detail/symbols.hpp"
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<LowLevel::Abi> :
		GeneratedDataClassSymbolicTraits
		<
			LowLevel::Abi,
			SymbolicTypeExportTraits<detail::symbols::LowLevel::Abi::symbol>,
			SymbolicTypeImportTraits<detail::symbols::LowLevel::Abi::value>,
			SymbolicCanonicalFieldTraits<[]() { return detail::symbols::LowLevel::Abi::HyphenatedTuple::symbol(); }, &LowLevel::Abi::GetHyphenatedTuple>
		>
	{
	};
}

#endif
