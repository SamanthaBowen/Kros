#include <array>
#include <iostream>
#include <tuple>
#include <vector>

#include "Symbolic/Blobs/ArrayBlob.hpp"
#include "Symbolic/Blobs/ExpressionBlob.hpp"
#include "Symbolic/Blobs/ListBlob.hpp"
#include "Symbolic/Blobs/PrimitiveBlob.hpp"
#include "Symbolic/Blobs/StructBlob.hpp"
#include "Symbolic/Blobs/SymbolBlob.hpp"
#include "Symbolic/Blobs/TupleBlob.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Blobs;

struct Vec3
{
	double X, Y, Z;

	Vec3(double x, double y, double z) :
		X(x), Y(y), Z(z)
	{
	}
};

int main()
{
	vector<char> data;
	//tuple<bool, int, char> objectWrite = {true, 1024, 'C'};
	Vec3 objectWrite(1.1, 7.1, 5.0);

	//auto blob = TupleBlob<PrimitiveBlob<bool, order::big>, PrimitiveBlob<int, order::big>, PrimitiveBlob<char, order::big>>();
	auto blob =
		StructBlob
		<
			Vec3,
			StructMember<Vec3, double, &Vec3::X, 0, PrimitiveBlob<double, order::native>>,
			StructMember<Vec3, double, &Vec3::Y, 1, PrimitiveBlob<double, order::native>>,
			StructMember<Vec3, double, &Vec3::Z, 2, PrimitiveBlob<double, order::native>>
		>();

	data.reserve(blob.GetWriteSize(objectWrite));
	blob.Write(objectWrite, data);

	char *dataRead = data.data();
	auto objectRead = blob.Read<decltype(objectWrite)>(dataRead);

	//cout << get<0>(mObjectRead) << ", " << get<1>(mObjectRead) << ", " << get<2>(mObjectRead);
	cout << objectRead.X << ", " << objectRead.Y << ", " << objectRead.Z;
	cout << endl;

	return 0;
}
