#include <Unicorn/Core/Symbolic/SymbolicNamespace.hpp>
#include "Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

decltype(SymbolicNamespace::sMappingFunctions) SymbolicNamespace::sMappingFunctions =
{
	{ typeid(void), []() { return Common::Standard::Unit::expression().clone_unique(); } },
	{ typeid(bool), []() { return Common::Standard::Bool::expression().clone_unique(); } },
	{ typeid(int8_t), []() { return Common::Standard::Int::Apply(8).clone_unique(); } },
	{ typeid(int16_t), []() { return Common::Standard::Int::Apply(16).clone_unique(); } },
	{ typeid(int32_t), []() { return Common::Standard::Int::Apply(32).clone_unique(); } },
	{ typeid(int64_t), []() { return Common::Standard::Int::Apply(64).clone_unique(); } },
	{ typeid(uint8_t), []() { return Common::Standard::UInt::Apply(8).clone_unique(); } },
	{ typeid(uint16_t), []() { return Common::Standard::UInt::Apply(16).clone_unique(); } },
	{ typeid(uint32_t), []() { return Common::Standard::UInt::Apply(32).clone_unique(); } },
	{ typeid(uint64_t), []() { return Common::Standard::UInt::Apply(64).clone_unique(); } },
	{ typeid(float), []() { return Common::Standard::Float::Apply(32).clone_unique(); } },
	{ typeid(double), []() { return Common::Standard::Float::Apply(64).clone_unique(); } }
};

unique_ptr<Expression> SymbolicNamespace::Express(std::type_index typeIndex)
{
	if (SymbolicNamespace::sMappingFunctions.count(typeIndex) > 0)
		return SymbolicNamespace::sMappingFunctions[typeIndex]();
	else
		throw logic_error("The given C++ type does not have a corresponding Symbolic type.");
}

SymbolicNamespace::SymbolicNamespace(std::type_index typeIndex) :
	mUniqueExpression(Express(typeIndex))
{
}
