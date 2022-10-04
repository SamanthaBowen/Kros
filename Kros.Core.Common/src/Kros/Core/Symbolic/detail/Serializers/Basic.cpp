#include "Basic.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool Serializer<bool>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return Serializer<uint8_t>::Read(data, extra) > 0;
}

void Serializer<bool>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, bool obj)
{
	Serializer<uint8_t>::Write(data, extra, obj ? 1 : 0);
}
