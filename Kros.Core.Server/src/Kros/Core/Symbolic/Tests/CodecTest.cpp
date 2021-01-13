#include "CodecTest.hpp"

#include <array>
#include <iostream>
#include <tuple>
#include <vector>

#include <boost/uuid/nil_generator.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <Kros/Utils/Id.hpp>

#include "Kros/Core/Symbolic/Common/Standard.hpp"

//#include "Kros/Core/Symbolic/Codecs/ArrayCodec.hpp"
//#include "Kros/Core/Symbolic/Codecs/EncodingTaggedObjectCodec.hpp"
//#include "Kros/Core/Symbolic/Codecs/ExpressionCodec.hpp"
#include "Kros/Core/Symbolic/Codecs/IdCodec.hpp"
#include "Kros/Core/Symbolic/Codecs/ListCodec.hpp"
#include "Kros/Core/Symbolic/Codecs/ObjectCodec.hpp"
#include "Kros/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
//#include "Kros/Core/Symbolic/Codecs/SymbolCodec.hpp"
//#include "Kros/Core/Symbolic/Codecs/TupleCodecs.hpp"
#include "Kros/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"

using namespace std;
//using namespace boost::endian;
using namespace boost::uuids;

using namespace Kros::Utils;

//using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::Codecs;
/*
using namespace Kros::Core::Symbolic::Common;
using namespace Kros::Core::Symbolic::Expressions;
using namespace Kros::Core::Symbolic::Tests;

namespace
{
	struct Vec3
	{
		double X, Y, Z;

		Vec3(double x, double y, double z) :
			X(x), Y(y), Z(z)
		{
		}
	};
}
*/

static void TestIdCodec()
{
	vector<char> data;
	Id objectWrite = Id(KROS_CORE_SYMBOLIC_COMMON_STANDARD_INTERFACE_UUID, "Nachos");

	auto codec = IdCodec();

	data.reserve(codec.GetWriteSize(objectWrite));
	codec.Write(objectWrite, data);

	const char *dataRead = data.data();
	auto objectRead = codec.Read<decltype(objectWrite)>(dataRead);

	cout << "{" << to_string(objectRead.Uuid) << ", \"" << objectRead.ReverseDomainName << "\"}" << endl;
}

static void TestObjectCodec()
{
	vector<char> data;
	vector<int32_t> objectWrite = { 0, 1, 10, 100, 1, 2, 4 };

	//auto codec = ListCodec<PrimitiveCodec<int32_t>, PrimitiveCodec<int64_t>>();

	// If ObjectCodec accepted a Context, we would pass null anyway.
	auto codec = ObjectCodec();

	data.reserve(codec.GetWriteSize(objectWrite));
	codec.Write(objectWrite, data);

	const char *dataRead = data.data();
	auto objectRead = codec.Read<decltype(objectWrite)>(dataRead);

	cout << "{ ";

	for (auto item : objectRead)
		cout << item << " ";

	cout << "}" << endl;
}

void Tests::TestCodecs()
{
	TestIdCodec();
}
