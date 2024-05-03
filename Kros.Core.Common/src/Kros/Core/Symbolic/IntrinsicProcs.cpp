#include "IntrinsicProcs.hpp"

#include "detail/Serializers/Functions.hpp"
#include "detail/Serializers/Object.hpp"
#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ReturnProc Serializer<ReturnProc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return ReturnProc { Serializer<Object>::Read(data, meta) };
}

void Serializer<ReturnProc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ReturnProc& obj)
{
	Serializer<Object>::Write(data, meta, obj.Result);
}

FiatDataClass ReturnProc::symbolic_type()
{
	return Standard::ReturnProc::value();
}

string ReturnProc::to_string() const
{
	ostringstream str;

	str << "returnproc.instancewithresult(" << Result.to_literal_string() << ")";

	return str.str();
}

Object ReturnProc::Invoke() const
{
	return Result;
}
