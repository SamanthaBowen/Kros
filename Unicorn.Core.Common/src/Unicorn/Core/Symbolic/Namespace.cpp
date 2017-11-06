#include "Namespace.hpp"

#include "Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	Namespace GetNamespace(uint64_t index);
	uint64_t GetNamespaceIndex(const Namespace &namespace_);
}
}
}

decltype(Namespace::sMappingFunctions) Namespace::sMappingFunctions =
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

Namespace Namespace::GetRootNamespace()
{
	return CurrentContext::GetNamespace(RootNamespaceIndex);
}

unique_ptr<Expression> Namespace::Express(std::type_index typeIndex)
{
	if (Namespace::sMappingFunctions.count(typeIndex) > 0)
		return Namespace::sMappingFunctions[typeIndex]();
	else
		throw logic_error("The given C++ type does not have a corresponding Symbolic type.");
}

Namespace::Namespace(std::type_index typeIndex)
{
	// TODO: Implement
	throw logic_error("Internal Error: Conversion from C++ type_info to Symbolic namespace not yet supported.");
}

utf8 Namespace::to_string() const
{
	return "namespace("s + CurrentContext::GetNamespaceIndex(*this) + ")"s;
}
