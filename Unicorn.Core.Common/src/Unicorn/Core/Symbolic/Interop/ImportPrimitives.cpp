#include "Import.hpp"

#include <limits>

using namespace std;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Interop;

const Symbol &ImportType<monostate>::symbol = Common::Standard::Unit::get_symbol();
const Symbol &ImportType<void>::symbol = Common::Standard::Unit::get_symbol();
const Symbol &ImportType<bool>::symbol = Common::Standard::Bool::get_symbol();
const Symbol &ImportType<int8_t>::symbol = Common::Standard::Int::get_symbol();
const Symbol &ImportType<int16_t>::symbol = Common::Standard::Int::get_symbol();
const Symbol &ImportType<int32_t>::symbol = Common::Standard::Int::get_symbol();
const Symbol &ImportType<int64_t>::symbol = Common::Standard::Int::get_symbol();
const Symbol &ImportType<uint8_t>::symbol = Common::Standard::UInt::get_symbol();
const Symbol &ImportType<uint16_t>::symbol = Common::Standard::UInt::get_symbol();
const Symbol &ImportType<uint32_t>::symbol = Common::Standard::UInt::get_symbol();
const Symbol &ImportType<uint64_t>::symbol = Common::Standard::UInt::get_symbol();
const Symbol &ImportType<float>::symbol = Common::Standard::Float::get_symbol();
const Symbol &ImportType<double>::symbol = Common::Standard::Float::get_symbol();

bool ImportType<void>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags)
{
	monostate out;

	return obj.TryGet<monostate>(out);
}

SymbolicObject ImportType<monostate>::Symbolize(monostate obj, const InteropFlags &flags)
{
	return SymbolicObject(obj);
}

bool ImportType<monostate>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, monostate &out)
{
	return obj.TryGet(out);
}

SymbolicObject ImportType<bool>::Symbolize(bool obj, const InteropFlags &flags)
{
	return SymbolicObject(obj);
}

bool ImportType<bool>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, bool &out)
{
	return obj.TryGet(out);
}

SymbolicObject ImportType<int8_t>::Symbolize(int8_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<int8_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int8_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if (outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<int16_t>::Symbolize(int16_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<int16_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int16_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if (outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<int32_t>::Symbolize(int32_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<int32_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int32_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if (outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<int64_t>::Symbolize(int64_t obj, const InteropFlags &flags)
{
	return SymbolicObject(obj);
}

bool ImportType<int64_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int64_t &out)
{
	return obj.TryGet(out);
}

SymbolicObject ImportType<uint8_t>::Symbolize(uint8_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<uint8_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint8_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if
		(
			(std::numeric_limits<decay_t<decltype(out)>>::lowest() <= outI64) &&
			(outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		)
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<uint16_t>::Symbolize(uint16_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<uint16_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint16_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if
		(
			(std::numeric_limits<decay_t<decltype(out)>>::lowest() <= outI64) &&
			(outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		)
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<uint32_t>::Symbolize(uint32_t obj, const InteropFlags &flags)
{
	return SymbolicObject(int64_t(obj));
}

bool ImportType<uint32_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint32_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if
		(
			(std::numeric_limits<decay_t<decltype(out)>>::lowest() <= outI64) &&
			(outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		)
		{
			out = outI64;
			return true;
		}
	}

	return false;
}

SymbolicObject ImportType<uint64_t>::Symbolize(uint64_t obj, const InteropFlags &flags)
{
	return SymbolicObject(uint64_t(obj));
}

bool ImportType<uint64_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint64_t &out)
{
	int64_t outI64;

	if (obj.TryGet(outI64))
	{
		if
		(
			(std::numeric_limits<decay_t<decltype(out)>>::lowest() <= outI64) &&
			(outI64 <= std::numeric_limits<decay_t<decltype(out)>>::max())
		)
		{
			out = outI64;
			return true;
		}
	}
	else if (obj.TryGet(out))
		return true;

	return false;
}

SymbolicObject ImportType<float>::Symbolize(float obj, const InteropFlags &flags)
{
	return SymbolicObject(double(obj));
}

bool ImportType<float>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, float &out)
{
	double outF64;

	if (obj.TryGet(outF64))
	{
		out = outF64;
		return true;
	}

	return false;
}

SymbolicObject ImportType<double>::Symbolize(double obj, const InteropFlags &flags)
{
	return SymbolicObject(obj);
}

bool ImportType<double>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, double &out)
{
	return obj.TryGet(out);
}

SymbolicObject ImportType<nullptr_t>::Symbolize(nullptr_t obj, const InteropFlags &flags)
{
	return SymbolicObject(obj);
}

bool ImportType<nullptr_t>::TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, nullptr_t &out)
{
	return obj.TryGet(out);
}
