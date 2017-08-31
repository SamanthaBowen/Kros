#include "LiteralTest.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <tuple>
#include <vector>

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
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

void Tests::TestLiterals()
{
	Literal t(true);
	Literal f(false);

	Literal zero(0);
	Literal i8(-120);
	Literal u8(120);
	Literal i64(numeric_limits<int64_t>::lowest());
	Literal u64(numeric_limits<uint64_t>::max());
	Literal f32(0.5f);
	Literal f64(0.5 + numeric_limits<double>::epsilon());

	cout << true << " = " << t.GetValue<bool>() << endl;
	cout << false << " = " << f.GetValue<bool>() << endl;

	cout << "0 = " << zero.GetValue<int16_t>() << endl;
	cout << "-120 = " << i8.GetValue<int16_t>() << endl;
	cout << "120 = " << u8.GetValue<uint16_t>() << endl;
	cout << "int64.min = " << i64.GetValue<int64_t>() << endl;
	cout << "uint64.max = " << u64.GetValue<uint64_t>() << endl;

	float f32V = f32.GetValue<float>();
	cout << 0.5f << " = " << f32V << endl;

	double f64V = f64.GetValue<double>();
	cout << 0.5 << " + epsilon = " << f64V << endl;

	cout << endl;
}
