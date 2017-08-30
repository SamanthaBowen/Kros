#include <Unicorn/Core/Symbolic/Blobs/ConstructorStructBlob.hpp>
#include "BlobTest.hpp"

#include <array>
#include <iostream>
#include <tuple>
#include <vector>

#include "Unicorn/Core/Symbolic/Blobs/ArrayBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/ExpressionBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/ListBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/PrimitiveBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/RuntimeTypedBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/SymbolBlob.hpp"
#include "Unicorn/Core/Symbolic/Blobs/TupleBlob.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Common;
using namespace Unicorn::Core::Symbolic::Blobs;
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

void Tests::TestBlobs()
{
	vector<char> data;
	//tuple<bool, int, char> objectWrite = {true, 1024, 'C'};
	//Vec3 objectWrite(1.1, 7.1, 5.0);
	vector<int32_t> objectWrite = { 42, 0, 47 };

	//auto blob = TupleBlob<PrimitiveBlob<bool, order::big>, PrimitiveBlob<int, order::big>, PrimitiveBlob<char, order::big>>();
	/*auto blob =
		StructBlob
		<
			Vec3,
			StructMember<Vec3, double, &Vec3::X, 0, PrimitiveBlob<double, order::native>>,
			StructMember<Vec3, double, &Vec3::Y, 1, PrimitiveBlob<double, order::native>>,
			StructMember<Vec3, double, &Vec3::Z, 2, PrimitiveBlob<double, order::native>>
		>();*/
	auto i32 = Apply(Standard::Int_::expression(), Literal(32));
	auto listI32 = Apply(Standard::Collections::List::expression(), i32);
	//auto blob = RuntimeTypedBlob(&listI32);
	//auto blob = ListBlob<PrimitiveBlob<unsigned long, boost::endian::order::native>, RuntimeTypedBlob>(RuntimeTypedBlob(&i32));

	//data.reserve(blob.GetWriteSize(objectWrite));
	//blob.Write(objectWrite, data);

	const char *dataRead = data.data();
	//auto objectRead = blob.Read<decltype(objectWrite)>(dataRead);

	//cout << get<0>(mObjectRead) << ", " << get<1>(mObjectRead) << ", " << get<2>(mObjectRead);
	//cout << objectRead.X << ", " << objectRead.Y << ", " << objectRead.Z;

	cout << "{ ";

	//for (auto item : objectRead)
	//	cout << item << " ";

	cout << "}" << endl;
}
