#include "CodecTest.hpp"

/*
#include <array>
#include <iostream>
#include <tuple>
#include <vector>
*/

//#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

//#include "Unicorn/Core/Symbolic/Codecs/ArrayCodec.hpp"
//#include "Unicorn/Core/Symbolic/Codecs/EncodingTaggedObjectCodec.hpp"
//#include "Unicorn/Core/Symbolic/Codecs/ExpressionCodec.hpp"
//#include "Unicorn/Core/Symbolic/Codecs/ListCodec.hpp"
//#include "Unicorn/Core/Symbolic/Codecs/PrimitiveCodec.hpp"
//#include "Unicorn/Core/Symbolic/Blobs/RuntimeTypedBlob.hpp"
//#include "Unicorn/Core/Symbolic/Codecs/SymbolCodec.hpp"
//#include "Unicorn/Core/Symbolic/Blobs/TupleBlob.hpp"

/*
using namespace std;
using namespace boost::endian;

using namespace Unicorn::Core;
*/using namespace Unicorn::Core::Symbolic;/*
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Common;
using namespace Unicorn::Core::Symbolic::Expressions;
using namespace Unicorn::Core::Symbolic::Tests;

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

void Tests::TestCodecs()
{
	/*
	vector<char> data;
	vector<int32_t> objectWrite = { 0, 1, 10, 100, 1, 2, 4 };

	//auto codec = ListCodec<PrimitiveCodec<int32_t, boost::endian::order::native>, PrimitiveCodec<int64_t, boost::endian::order::native>>();
	auto codec = EncodingTaggedObjectCodec(nullptr);
	//auto codec =
	//	ListCodec<RuntimeEncodedObjectCodec, PrimitiveCodec<unsigned long, boost::endian::order::native>>
	//	(RuntimeEncodedObjectCodec(Codecs::detail::EncodingTagHead::Primitive4ByteNative, nullptr));

	data.reserve(codec.GetWriteSize(objectWrite));
	codec.Write(objectWrite, data);

	const char *dataRead = data.data();
	auto objectRead = codec.Read<decltype(objectWrite)>(dataRead);

	cout << "{ ";

	for (auto item : objectRead)
		cout << item << " ";

	cout << "}" << endl;
	*/
}
