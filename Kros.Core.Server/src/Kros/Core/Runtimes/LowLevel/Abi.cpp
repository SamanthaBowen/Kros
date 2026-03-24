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

#include "Abi.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::LowLevel;
using namespace Kros::Core::LowLevel::CCpp;

namespace
{
	optional<string_view> GetNextHyphenatedToken(string_view& str)
	{
		if (str.empty())
			return nullopt;

		auto next = str.find('-');

		const auto result = str.substr(0, next);

		next = str.find('-');
		if (next == string_view::npos)
			str = str.substr(next);
		str = str.substr(next + 1);

		return result;
	}

	bool IsAny(string_view token)
	{
		return (token == "any") or (token == "*");
	}
}

Abi::Abi(utf8_view hyphenatedTuple)
{
	string_view str = hyphenatedTuple;

	{
		auto architectureStr = GetNextHyphenatedToken(str).value_or("*");

		if (IsAny(architectureStr))
			return;

		mArchitecture = MakeArchitecture(architectureStr);
	}

	if (auto subarchitectureStr = GetNextHyphenatedToken(str))
	{
		if (IsAny(*subarchitectureStr))
			mSubarchitecture = nullopt;
		else
			mSubarchitecture = Subarchitecture(*mArchitecture, *subarchitectureStr);
	}
	else
		return;

	if (auto kernelStr = GetNextHyphenatedToken(str))
	{
		if (IsAny(*kernelStr))
			mKernel = nullopt;
		else
			mKernel = KernelAbi(*mArchitecture, MakeKernelId(*kernelStr));
	}
	else
		return;

	if (auto runtimeStr = GetNextHyphenatedToken(str))
	{
		if (IsAny(*runtimeStr))
			return;

		mRuntime = RuntimeAbi(*mArchitecture, *runtimeStr);
	}
	else
		return;

	if (auto cLanguageStr = GetNextHyphenatedToken(str))
	{
		if (IsAny(*cLanguageStr))
			return;

		auto cLanguageAbi = CLanguageAbi(*mRuntime, *cLanguageStr);

		if (auto cStdLibStr = GetNextHyphenatedToken(str))
		{
			if (IsAny(*cStdLibStr))
				mC = cLanguageAbi;
			else
				mC = CStandardLibraryAbi(cLanguageAbi, MakeCStandardLibraryId(*cStdLibStr));
		}
		else
			mC = cLanguageAbi;
	}
	else
		return;

	if (auto cppLanguageStr = GetNextHyphenatedToken(str))
	{
		if (IsAny(*cppLanguageStr))
			return;

		auto cppLanguageAbi = CppLanguageAbi(mC->GetLanguageAbi(), *cppLanguageStr);

		if (auto cppStdLibStr = GetNextHyphenatedToken(str))
		{
			if (IsAny(*cppStdLibStr))
				mCpp = cppLanguageAbi;
			else
				mCpp = CppStandardLibraryAbi(cppLanguageAbi, MakeCppStandardLibraryId(*cppStdLibStr));
		}
		else
			mCpp = cppLanguageAbi;
	}
	else
		return;
}

utf8 Abi::GetHyphenatedTuple() const
{
	if (mArchitecture)
	{
		utf8 result;

		if (mSubarchitecture)
			result = mSubarchitecture->to_string();
		else
			result = to_string(*mArchitecture);

		if (mKernel)
			result += "-" + to_string(mKernel->Kernel);
		else
			result += "-*";

		if (mRuntime)
		{
			result += mRuntime->GetHyphenatedTupleSuffix();

			if (mC)
			{
				result += mC->GetHyphenatedTupleSuffix();

				if (mCpp)
					result += mCpp->GetHyphenatedTupleSuffix();
			}
		}

		return result;
	}
	else
		return "any";
}
