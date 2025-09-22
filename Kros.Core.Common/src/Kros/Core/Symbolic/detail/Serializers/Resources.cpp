#include "Resources.hpp"

#include "Integers.hpp"
#include "Collections.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<uuid>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	data = data.subspan(16);
}

namespace
{
	uint8_t ReadByte(array_view<uint8_t>& data, const ObjectDataMeta* meta)
	{
		return Serializer<uint8_t>::Read(data, meta);
	}
}

uuid Serializer<uuid>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return
		uuid
		({
			ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta),
			ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta),
			ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta),
			ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta), ReadByte(data, meta)
		});
}

void Serializer<uuid>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, uuid obj)
{
	for (uint8_t b : obj)
		Serializer<uint8_t>::Write(data, meta, b);
}
