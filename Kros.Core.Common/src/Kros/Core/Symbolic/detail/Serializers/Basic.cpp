#include "Basic.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<bool>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	return Serializer<uint8_t>::Skip(data, meta, outMeta);
}

bool Serializer<bool>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Serializer<uint8_t>::Read(data, meta) > 0;
}

void Serializer<bool>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, bool obj)
{
	Serializer<uint8_t>::Write(data, meta, obj ? 1 : 0);
}
