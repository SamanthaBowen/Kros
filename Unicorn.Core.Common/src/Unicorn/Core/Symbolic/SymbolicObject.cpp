#include "SymbolicObject.hpp"

#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject::SymbolicObject(const SymbolicObject &obj) :
	mVariant(obj.mVariant)
{
}

SymbolicObject::SymbolicObject(SymbolicObject &&obj) :
	mVariant(move(obj.mVariant))
{
}

SymbolicObject::SymbolicObject(const std::nullptr_t &obj) :
	mVariant(nullptr)
{
}

SymbolicObject::SymbolicObject(const std::monostate &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(bool obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(int8_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(int16_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(int32_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(int64_t obj) :
	mVariant(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint8_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint16_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint32_t obj) :
	SymbolicObject(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint64_t obj) :
	mVariant(std::monostate())
{
	if (obj <= std::numeric_limits<int64_t>::max())
		mVariant = int64_t(obj);
	else
		mVariant = uint64_t(obj);
}

SymbolicObject::SymbolicObject(double obj) :
	mVariant(std::monostate())
{
	if (obj == double(int64_t(obj)))
		mVariant = int64_t(obj);
	else if (obj == double(uint64_t(obj)))
		mVariant = uint64_t(obj);
	else
		mVariant = double(obj);
}

SymbolicObject::SymbolicObject(SymbolicStruct &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(const Utils::Text::utf8 &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(Symbol obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(const Expression &obj) :
	mVariant(poly<Expression>(obj))
{
}

SymbolicObject::SymbolicObject(poly<Expression> obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(const shared_ptr<Expression> &obj) :
	mVariant(poly<Expression>(*obj))
{
}

SymbolicObject::SymbolicObject(SymbolicNamespace &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(SymbolicCanonical &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(std::shared_ptr<RemoteObject> &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject &SymbolicObject::operator=(const SymbolicObject &rhs)
{
	mVariant = rhs.mVariant;
	return *this;
}

SymbolicObject &SymbolicObject::operator=(SymbolicObject &&rhs)
{
	mVariant = std::move(rhs.mVariant);
	return *this;
}

bool SymbolicObject::operator==(const SymbolicObject &rhs) const
{
	if (GetCatagory() != rhs.GetCatagory())
		return false;
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				return Get<Catagory::Null>() == rhs.Get<Catagory::Null>();
			case Catagory::Unit:
				return Get<Catagory::Unit>() == rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() == rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() == rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() == rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() == rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() == rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() == rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() == rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() == rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() == rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() == rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() == rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() == rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() == rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() == rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

bool SymbolicObject::operator!=(const SymbolicObject &rhs) const
{
	if (GetCatagory() != rhs.GetCatagory())
		return true;
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				return Get<Catagory::Null>() != rhs.Get<Catagory::Null>();
			case Catagory::Unit:
				return Get<Catagory::Unit>() != rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() != rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() != rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() != rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() != rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() != rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() != rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() != rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() != rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() != rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() != rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() != rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() != rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() != rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() != rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

bool SymbolicObject::operator<(const SymbolicObject &rhs) const
{
	if (GetCatagory() != rhs.GetCatagory())
		return (GetCatagory() < rhs.GetCatagory());
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				//return Get<detail::Catagory::Null>() < rhs.Get<detail::Catagory::Null>();
				return false;
			case Catagory::Unit:
				return Get<Catagory::Unit>() < rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() < rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() < rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() < rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() < rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() < rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() < rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() < rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() < rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() < rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() < rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() < rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() < rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() < rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() < rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

bool SymbolicObject::operator>(const SymbolicObject &rhs) const
{
	if (GetCatagory() != rhs.GetCatagory())
		return (GetCatagory() > rhs.GetCatagory());
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				//return Get<detail::Catagory::Null>() > rhs.Get<detail::Catagory::Null>();
				return false;
			case Catagory::Unit:
				return Get<Catagory::Unit>() > rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() > rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() > rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() > rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() > rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() > rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() > rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() > rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() > rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() > rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() > rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() > rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() > rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() > rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() > rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

bool SymbolicObject::operator<=(const SymbolicObject &rhs) const
{
	if (mVariant.index() != rhs.mVariant.index())
		return (mVariant.index() <= rhs.mVariant.index());
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				//return Get<detail::Catagory::Null>() <= rhs.Get<detail::Catagory::Null>();
				return true;
			case Catagory::Unit:
				return Get<Catagory::Unit>() <= rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() <= rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() <= rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() <= rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() <= rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() <= rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() <= rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() <= rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() <= rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() <= rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() <= rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() <= rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() <= rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() <= rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() <= rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

bool SymbolicObject::operator>=(const SymbolicObject &rhs) const
{
	if (GetCatagory() != rhs.GetCatagory())
		return (GetCatagory() >= rhs.GetCatagory());
	else
	{
		switch (GetCatagory())
		{
			case Catagory::Null:
				//return Get<detail::Catagory::Null>() >= rhs.Get<detail::Catagory::Null>();
				return true;
			case Catagory::Unit:
				return Get<Catagory::Unit>() >= rhs.Get<Catagory::Unit>();
			case Catagory::Bool:
				return Get<Catagory::Bool>() >= rhs.Get<Catagory::Bool>();
			case Catagory::Int64:
				return Get<Catagory::Int64>() >= rhs.Get<Catagory::Int64>();
			case Catagory::UInt64:
				return Get<Catagory::UInt64>() >= rhs.Get<Catagory::UInt64>();
			case Catagory::Float64:
				return Get<Catagory::Float64>() >= rhs.Get<Catagory::Float64>();
			case Catagory::Array:
				return Get<Catagory::Array>() >= rhs.Get<Catagory::Array>();
			case Catagory::List:
				return Get<Catagory::List>() >= rhs.Get<Catagory::List>();
			case Catagory::Set:
				return Get<Catagory::Set>() >= rhs.Get<Catagory::Set>();
			case Catagory::Struct:
				return Get<Catagory::Struct>() >= rhs.Get<Catagory::Struct>();
			case Catagory::Unicode:
				return Get<Catagory::Unicode>() >= rhs.Get<Catagory::Unicode>();
			case Catagory::Symbol:
				return Get<Catagory::Symbol>() >= rhs.Get<Catagory::Symbol>();
			case Catagory::Expression:
				return Get<Catagory::Expression>() >= rhs.Get<Catagory::Expression>();
			case Catagory::Namespace:
				return Get<Catagory::Namespace>() >= rhs.Get<Catagory::Namespace>();
			case Catagory::InstanceWithCanonical:
				return Get<Catagory::InstanceWithCanonical>() >= rhs.Get<Catagory::InstanceWithCanonical>();
			case Catagory::ReferencedTransient:
				return Get<Catagory::ReferencedTransient>() >= rhs.Get<Catagory::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

size_t SymbolicObject::hash_code() const
{
	auto catagory = GetCatagory();

	switch (catagory)
	{
		case Catagory::Null:
			return combined_hash(catagory, Get<Catagory::Null>());
		case Catagory::Unit:
			return combined_hash(catagory, Get<Catagory::Unit>());
		case Catagory::Bool:
			return combined_hash(catagory, Get<Catagory::Bool>());
		case Catagory::Int64:
			return combined_hash(catagory, Get<Catagory::Int64>());
		case Catagory::UInt64:
			return combined_hash(catagory, Get<Catagory::UInt64>());
		case Catagory::Float64:
			return combined_hash(catagory, Get<Catagory::Float64>());
		case Catagory::Array:
			return combined_hash(catagory, collection_hash(Get<Catagory::Array>()));
		case Catagory::List:
			return combined_hash(catagory, collection_hash(Get<Catagory::List>()));
		case Catagory::Set:
			return combined_hash(catagory, collection_hash(Get<Catagory::Set>()));
		case Catagory::Struct:
			return Get<Catagory::Struct>().hash_code();
		case Catagory::Unicode:
			return combined_hash(catagory, Get<Catagory::Unicode>());
		case Catagory::Symbol:
			return combined_hash(catagory, Get<Catagory::Symbol>());
		case Catagory::Expression:
			return combined_hash(catagory, Get<Catagory::Expression>());
		case Catagory::Namespace:
			return combined_hash(catagory, Get<Catagory::Namespace>());
		case Catagory::InstanceWithCanonical:
			return combined_hash(catagory, Get<Catagory::InstanceWithCanonical>());
		case Catagory::ReferencedTransient:
			return combined_hash(catagory, Get<Catagory::ReferencedTransient>());
	}
}

utf8 SymbolicObject::to_string() const
{
	auto catagory = GetCatagory();

	switch (catagory)
	{
		case Catagory::Null:
			return "null";
		case Catagory::Unit:
			return "unit.instance";
		case Catagory::Bool:
			return Get<Catagory::Bool>() ? "true" : "false";
		case Catagory::Int64:
			return std::to_string(Get<Catagory::Int64>());
		case Catagory::UInt64:
			return std::to_string(Get<Catagory::UInt64>());
		case Catagory::Float64:
			return std::to_string(Get<Catagory::Float64>());
		case Catagory::Array:
		{
			utf8 str = "array [";
			auto &array = Get<Catagory::Array>();

			if (array.size() > 0)
				str += array[0].to_string();

			for (size_t i = 1; i < array.size(); ++i)
				str += ", " + array[i].to_string();

			return str + "]";
		}
		case Catagory::List:
		{
			utf8 str = "list <";
			auto &array = Get<Catagory::List>();

			if (array.size() > 0)
				str += array[0].to_string();

			for (size_t i = 1; i < array.size(); ++i)
				str += ", " + array[i].to_string();

			return str + ">";
		}
		case Catagory::Set:
		{
			utf8 str = "set{";
			auto &set = Get<Catagory::Set>();

			bool first = true;
			for (auto &&item : set)
			{
				if (!first)
					str += ", ";
				else
					first = false;

				str += item.to_string();
			}

			return str + "}";
		}
		case Catagory::Struct:
		{
			utf8 str = "struct{";
			auto &set = Get<Catagory::Struct>();

			bool first = true;
			for (auto &&item : set.Members)
			{
				if (!first)
					str += ", ";
				else
					first = false;

				str += item.first.GetFullName() + ":" + item.second.to_string();
			}

			return str + "}";
		}
		case Catagory::Unicode:
			return '\"' + Get<Catagory::Unicode>() + '\"';
		case Catagory::Symbol:
			return "symbol\"" + Get<Catagory::Symbol>().GetFullName() + '\"';
		case Catagory::Expression:
			return "expression\"" + Get<Catagory::Expression>()->ToString() + '\"';
		case Catagory::Namespace:
			return "type\"" + Get<Catagory::Namespace>().GetUniqueExpression().ToString() + '\"';
		case Catagory::InstanceWithCanonical:
		{
			auto &canonical = Get<Catagory::InstanceWithCanonical>();

			return canonical.Class.GetUniqueExpression().ToString() + '(' + canonical.Argument->to_string() + ')';
		}
		case Catagory::ReferencedTransient:
			// TODO: return std::to_string(const RemoteObject &obj)?
			// TODO: return Context::GetCurrent()->GetRemoteReference(Get<Catagory::ReferencedTransient>()).to_string();
			return "ReferencedTransient";
	}
}

void ValueGetter<void>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Unit:
			return;
		default:
			throw BadSymbolicCast("Object is not a \"Standard.unit\".");
	}
}

bool ValueGetter<bool>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Bool:
			return obj.Get<SymbolicObject::Catagory::Bool>();
		default:
			throw BadSymbolicCast("Object is not a \"Standard.bool\".");
	}
}

// TODO: DRY Princple

int8_t ValueGetter<int8_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if (numeric_limits<int8_t>::max() < val)
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.int(8)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.int(8)\".");
	}
}

int16_t ValueGetter<int16_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if (numeric_limits<int16_t>::max() < val)
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.int(16)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.int(16)\".");
	}
}

int32_t ValueGetter<int32_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if (numeric_limits<int32_t>::max() < val)
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.int(32)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.int(32)\".");
	}
}

int64_t ValueGetter<int64_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
			return obj.Get<SymbolicObject::Catagory::Int64>();
		default:
			throw BadSymbolicCast("Object is not a \"Standard.int(32)\".");
	}
}

uint8_t ValueGetter<uint8_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if ((val < 0) || (numeric_limits<uint8_t>::max() < val))
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.uint(8)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.uint(8)\".");
	}
}

uint16_t ValueGetter<uint16_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if ((val < 0) || (numeric_limits<uint16_t>::max() < val))
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.uint(16)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.uint(16)\".");
	}
}

uint32_t ValueGetter<uint32_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if ((val < 0) || (numeric_limits<uint32_t>::max() < val))
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.uint(32)\".");
			else
				return val;
		}
		default:
			throw BadSymbolicCast("Object is not a \"Standard.uint(32)\".");
	}
}

uint64_t ValueGetter<uint64_t>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if (val < 0)
				throw BadSymbolicCast("Object is a \"Standard.int(64)\" but not a \"Standard.uint(64)\".");
			else
				return val;
		}
		case SymbolicObject::Catagory::UInt64:
			return obj.Get<SymbolicObject::Catagory::UInt64>();
		default:
			throw BadSymbolicCast("Object is not a \"Standard.uint(64)\".");
	}
}

float ValueGetter<float>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
			return obj.Get<SymbolicObject::Catagory::Int64>();
		case SymbolicObject::Catagory::UInt64:
			return obj.Get<SymbolicObject::Catagory::UInt64>();
		case SymbolicObject::Catagory::Float64:
			return obj.Get<SymbolicObject::Catagory::Float64>();
		default:
			throw BadSymbolicCast("Object is not a \"Standard.floating\".");
	}
}

double ValueGetter<double>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
			return obj.Get<SymbolicObject::Catagory::Int64>();
		case SymbolicObject::Catagory::UInt64:
			return obj.Get<SymbolicObject::Catagory::UInt64>();
		case SymbolicObject::Catagory::Float64:
			return obj.Get<SymbolicObject::Catagory::Float64>();
		default:
			throw BadSymbolicCast("Object is not a \"Standard.floating\".");
	}
}
