#include "Misc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<nullptr_t>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
}

nullptr_t Serializer<nullptr_t>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return nullptr;
}

void Serializer<nullptr_t>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, nullptr_t obj)
{
}
