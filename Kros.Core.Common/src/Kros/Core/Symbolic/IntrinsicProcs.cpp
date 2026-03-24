/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
