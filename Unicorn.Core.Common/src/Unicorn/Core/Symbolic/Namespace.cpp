#include "Namespace.hpp"

#include "Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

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

namespace Unicorn
{
namespace Core
{
namespace CurrentContext
{
	RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
}
}
}

Namespace Namespace::GetRootNamespace()
{
	// TODO: Implement.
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
