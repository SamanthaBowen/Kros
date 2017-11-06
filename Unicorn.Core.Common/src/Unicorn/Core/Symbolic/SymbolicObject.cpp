#include "SymbolicObject.hpp"

#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject::SymbolicObject() :
	SymbolicObject(monostate())
{
}

SymbolicObject::SymbolicObject(const SymbolicObject &obj) :
	mVariant(obj.mVariant)
{
}

SymbolicObject::SymbolicObject(SymbolicObject &&obj) :
	mVariant(move(obj.mVariant))
{
}

SymbolicObject::SymbolicObject(const nullptr_t &obj) :
	mVariant(nullptr)
{
}

SymbolicObject::SymbolicObject(const monostate &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(bool obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(int64_t obj) :
	mVariant(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint64_t obj) :
	mVariant(monostate())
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

SymbolicObject::SymbolicObject(const Namespace &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(Namespace &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(const Function &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(Function &&obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(const Procedure &obj) :
	mVariant(obj)
{
}

SymbolicObject::SymbolicObject(Procedure &&obj) :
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
			case Catagory::Function:
				return Get<Catagory::Function>() == rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() == rhs.Get<Catagory::Procedure>();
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
			case Catagory::Function:
				return Get<Catagory::Function>() != rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() != rhs.Get<Catagory::Procedure>();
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
			case Catagory::Function:
				return Get<Catagory::Function>() < rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() < rhs.Get<Catagory::Procedure>();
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
			case Catagory::Function:
				return Get<Catagory::Function>() > rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() > rhs.Get<Catagory::Procedure>();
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
			case Catagory::Function:
				return Get<Catagory::Function>() <= rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() <= rhs.Get<Catagory::Procedure>();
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
			case Catagory::Function:
				return Get<Catagory::Function>() >= rhs.Get<Catagory::Function>();
			case Catagory::Procedure:
				return Get<Catagory::Procedure>() >= rhs.Get<Catagory::Procedure>();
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
		case Catagory::Function:
			return combined_hash(catagory, Get<Catagory::Function>());
		case Catagory::Procedure:
			return combined_hash(catagory, Get<Catagory::Procedure>());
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
			return Get<Catagory::Namespace>().to_string();
		case Catagory::Function:
			return Get<Catagory::Function>().to_string();
		case Catagory::Procedure:
			return Get<Catagory::Procedure>().to_string();
		case Catagory::InstanceWithCanonical:
		{
			auto &canonical = Get<Catagory::InstanceWithCanonical>();

			return canonical.Class.to_string() + '(' + canonical.Argument->to_string() + ')';
		}
		case Catagory::ReferencedTransient:
			// TODO: return std::to_string(const RemoteObject &obj)?
			// TODO: return Context::GetCurrent()->GetRemoteReference(Get<Catagory::ReferencedTransient>()).to_string();
			return "ReferencedTransient";
	}
}

bool ValueTryGetter<monostate>::operator()(const SymbolicObject &obj, monostate &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Unit:
			out = obj.Get<SymbolicObject::Catagory::Unit>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<nullptr_t>::operator()(const SymbolicObject &obj, nullptr_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Null:
			out = obj.Get<SymbolicObject::Catagory::Null>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<void>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Unit:
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<bool>::operator()(const SymbolicObject &obj, bool &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Bool:
			out = obj.Get<SymbolicObject::Catagory::Bool>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<int64_t>::operator()(const SymbolicObject &obj, int64_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
			out = obj.Get<SymbolicObject::Catagory::Int64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<uint64_t>::operator()(const SymbolicObject &obj, uint64_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
		{
			auto val = obj.Get<SymbolicObject::Catagory::Int64>();

			if (val >= 0)
			{
				out = val;
				return true;
			}
			else
				return false;
		}
		case SymbolicObject::Catagory::UInt64:
			out = obj.Get<SymbolicObject::Catagory::UInt64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<double>::operator()(const SymbolicObject &obj, double &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Int64:
			out = obj.Get<SymbolicObject::Catagory::Int64>();
			return true;
		case SymbolicObject::Catagory::UInt64:
			out = obj.Get<SymbolicObject::Catagory::UInt64>();
			return true;
		case SymbolicObject::Catagory::Float64:
			out = obj.Get<SymbolicObject::Catagory::Float64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<SymbolicStruct>::operator()(const SymbolicObject &obj, SymbolicStruct &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Catagory::Struct:
			out = obj.Get<SymbolicObject::Catagory::Struct>();
			return true;
		default:
			return false;
	}
}
