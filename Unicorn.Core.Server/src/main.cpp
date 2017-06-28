#include <array>
#include <iostream>
#include <tuple>
#include <vector>

#include "Symbolic/Blobs/ArrayBlob.hpp"
#include "Symbolic/Blobs/ListBlob.hpp"
#include "Symbolic/Blobs/PrimitiveBlob.hpp"
#include "Symbolic/Blobs/TupleBlob.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Blobs;

int main()
{
	vector<char> mData;
	tuple<bool, int, char> mObjectWrite = {true, 1024, 'C'};

	auto blob = TupleBlob<PrimitiveBlob<bool, order::big>, PrimitiveBlob<int, order::big>, PrimitiveBlob<char, order::big>>();

	mData.reserve(blob.GetWriteSize(mObjectWrite));
	blob.Write(mObjectWrite, mData);

	char *data = mData.data();
	auto mObjectRead = blob.Read<tuple<bool, int, char>>(data);

	cout << get<0>(mObjectRead) << ", " << get<1>(mObjectRead) << ", " << get<2>(mObjectRead);
	cout << endl;

	return 0;
}
