#include "LiteralConstructor.hpp"

using namespace std;
using boost::any;
using boost::any_cast;
using boost::none;
using boost::none_t;

using namespace Unicorn::Core::Symbolic::Expressions::detail;

const unordered_map<type_index, LiteralConstructor<any, void>::Handler>
LiteralConstructor<any, void>::sHandlers
{
	{typeid(nullptr_t), [](auto &&val) { return LiteralConstructor<nullptr_t>()(nullptr); } },
	{typeid(none_t), [](auto &&val) { return LiteralConstructor<none_t>()(none); } },
	{typeid(bool), [](auto &&val) { return LiteralConstructor<bool>()(any_cast<bool>(val)); } },
	{typeid(int8_t), [](auto &&val) { return LiteralConstructor<int8_t>()(any_cast<int8_t>(val)); } },
	{typeid(int16_t), [](auto &&val) { return LiteralConstructor<int16_t>()(any_cast<int16_t>(val)); } },
	{typeid(int32_t), [](auto &&val) { return LiteralConstructor<int32_t>()(any_cast<int32_t>(val)); } },
	{typeid(int64_t), [](auto &&val) { return LiteralConstructor<int64_t>()(any_cast<int64_t>(val)); } },
	{typeid(uint8_t), [](auto &&val) { return LiteralConstructor<uint8_t>()(any_cast<uint8_t>(val)); } },
	{typeid(uint16_t), [](auto &&val) { return LiteralConstructor<uint16_t>()(any_cast<uint16_t>(val)); } },
	{typeid(uint32_t), [](auto &&val) { return LiteralConstructor<uint32_t>()(any_cast<uint32_t>(val)); } },
	{typeid(uint64_t), [](auto &&val) { return LiteralConstructor<uint64_t>()(any_cast<uint64_t>(val)); } },
	{typeid(float), [](auto &&val) { return LiteralConstructor<float>()(any_cast<float>(val)); } },
	{typeid(double), [](auto &&val) { return LiteralConstructor<double>()(any_cast<uint64_t>(val)); } },
	{typeid(type_index), [](auto &&val) { return LiteralConstructor<type_index>()(any_cast<type_index>(val)); } }
};
