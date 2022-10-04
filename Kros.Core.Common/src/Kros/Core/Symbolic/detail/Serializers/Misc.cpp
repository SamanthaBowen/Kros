#include "Misc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<nullptr_t>::Skip(array_view<uint8_t>& data)
{
}

nullptr_t Serializer<nullptr_t>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return nullptr;
}

void Serializer<nullptr_t>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, nullptr_t obj)
{
}
