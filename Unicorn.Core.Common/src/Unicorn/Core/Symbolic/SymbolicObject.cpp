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
	mVariant(poly_any<Expression>(obj))
{
}

SymbolicObject::SymbolicObject(poly_any<Expression> obj) :
	mVariant(move(obj))
{
}

SymbolicObject::SymbolicObject(const shared_ptr<Expression> &obj) :
	mVariant(poly_any<Expression>(*obj))
{
}

SymbolicObject::SymbolicObject(const Namespace &obj) :
	mVariant(obj.mImpl)
{
}

SymbolicObject::SymbolicObject(Namespace &&obj) :
	mVariant(move(obj.mImpl))
{
}

SymbolicObject::SymbolicObject(const Function &obj) :
	mVariant(obj.mImpl)
{
}

SymbolicObject::SymbolicObject(Function &&obj) :
	mVariant(move(obj.mImpl))
{
}

SymbolicObject::SymbolicObject(const Procedure &obj) :
	mVariant(obj.mImpl)
{
}

SymbolicObject::SymbolicObject(Procedure &&obj) :
	mVariant(move(obj.mImpl))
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
			case Category::Null:
				return Get<Category::Null>() == rhs.Get<Category::Null>();
			case Category::Unit:
				return Get<Category::Unit>() == rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() == rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() == rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() == rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() == rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() == rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() == rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() == rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() == rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() == rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() == rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() == rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() == rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() == rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() == rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() == rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() == rhs.Get<Category::ReferencedTransient>();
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
			case Category::Null:
				return Get<Category::Null>() != rhs.Get<Category::Null>();
			case Category::Unit:
				return Get<Category::Unit>() != rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() != rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() != rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() != rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() != rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() != rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() != rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() != rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() != rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() != rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() != rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() != rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() != rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() != rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() != rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() != rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() != rhs.Get<Category::ReferencedTransient>();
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
			case Category::Null:
				//return Get<detail::Catagory::Null>() < rhs.Get<detail::Catagory::Null>();
				return false;
			case Category::Unit:
				return Get<Category::Unit>() < rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() < rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() < rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() < rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() < rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() < rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() < rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() < rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() < rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() < rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() < rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() < rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() < rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() < rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() < rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() < rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() < rhs.Get<Category::ReferencedTransient>();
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
			case Category::Null:
				//return Get<detail::Catagory::Null>() > rhs.Get<detail::Catagory::Null>();
				return false;
			case Category::Unit:
				return Get<Category::Unit>() > rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() > rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() > rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() > rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() > rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() > rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() > rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() > rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() > rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() > rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() > rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() > rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() > rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() > rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() > rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() > rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() > rhs.Get<Category::ReferencedTransient>();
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
			case Category::Null:
				//return Get<detail::Catagory::Null>() <= rhs.Get<detail::Catagory::Null>();
				return true;
			case Category::Unit:
				return Get<Category::Unit>() <= rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() <= rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() <= rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() <= rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() <= rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() <= rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() <= rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() <= rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() <= rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() <= rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() <= rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() <= rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() <= rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() <= rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() <= rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() <= rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() <= rhs.Get<Category::ReferencedTransient>();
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
			case Category::Null:
				//return Get<detail::Catagory::Null>() >= rhs.Get<detail::Catagory::Null>();
				return true;
			case Category::Unit:
				return Get<Category::Unit>() >= rhs.Get<Category::Unit>();
			case Category::Bool:
				return Get<Category::Bool>() >= rhs.Get<Category::Bool>();
			case Category::Int64:
				return Get<Category::Int64>() >= rhs.Get<Category::Int64>();
			case Category::UInt64:
				return Get<Category::UInt64>() >= rhs.Get<Category::UInt64>();
			case Category::Float64:
				return Get<Category::Float64>() >= rhs.Get<Category::Float64>();
			case Category::Array:
				return Get<Category::Array>() >= rhs.Get<Category::Array>();
			case Category::List:
				return Get<Category::List>() >= rhs.Get<Category::List>();
			case Category::Set:
				return Get<Category::Set>() >= rhs.Get<Category::Set>();
			case Category::Struct:
				return Get<Category::Struct>() >= rhs.Get<Category::Struct>();
			case Category::Unicode:
				return Get<Category::Unicode>() >= rhs.Get<Category::Unicode>();
			case Category::Symbol:
				return Get<Category::Symbol>() >= rhs.Get<Category::Symbol>();
			case Category::Expression:
				return Get<Category::Expression>() >= rhs.Get<Category::Expression>();
			case Category::Namespace:
				return Get<Category::Namespace>() >= rhs.Get<Category::Namespace>();
			case Category::Function:
				return Get<Category::Function>() >= rhs.Get<Category::Function>();
			case Category::Procedure:
				return Get<Category::Procedure>() >= rhs.Get<Category::Procedure>();
			case Category::InstanceWithCanonical:
				return Get<Category::InstanceWithCanonical>() >= rhs.Get<Category::InstanceWithCanonical>();
			case Category::ReferencedTransient:
				return Get<Category::ReferencedTransient>() >= rhs.Get<Category::ReferencedTransient>();
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}
}

size_t SymbolicObject::hash_code() const
{
	auto catagory = GetCatagory();

	switch (catagory)
	{
		case Category::Null:
			return combined_hash(catagory, Get<Category::Null>());
		case Category::Unit:
			return combined_hash(catagory, Get<Category::Unit>());
		case Category::Bool:
			return combined_hash(catagory, Get<Category::Bool>());
		case Category::Int64:
			return combined_hash(catagory, Get<Category::Int64>());
		case Category::UInt64:
			return combined_hash(catagory, Get<Category::UInt64>());
		case Category::Float64:
			return combined_hash(catagory, Get<Category::Float64>());
		case Category::Array:
			return combined_hash(catagory, collection_hash(Get<Category::Array>()));
		case Category::List:
			return combined_hash(catagory, collection_hash(Get<Category::List>()));
		case Category::Set:
			return combined_hash(catagory, collection_hash(Get<Category::Set>()));
		case Category::Struct:
			return Get<Category::Struct>().hash_code();
		case Category::Unicode:
			return combined_hash(catagory, Get<Category::Unicode>());
		case Category::Symbol:
			return combined_hash(catagory, Get<Category::Symbol>());
		case Category::Expression:
			return combined_hash(catagory, Get<Category::Expression>());
		case Category::Namespace:
			return combined_hash(catagory, Get<Category::Namespace>());
		case Category::Function:
			return combined_hash(catagory, Get<Category::Function>());
		case Category::Procedure:
			return combined_hash(catagory, Get<Category::Procedure>());
		case Category::InstanceWithCanonical:
			return combined_hash(catagory, Get<Category::InstanceWithCanonical>());
		case Category::ReferencedTransient:
			return combined_hash(catagory, Get<Category::ReferencedTransient>());
	}
}

utf8 SymbolicObject::to_string() const
{
	auto catagory = GetCatagory();

	switch (catagory)
	{
		case Category::Null:
			return "null";
		case Category::Unit:
			return "unit.instance";
		case Category::Bool:
			return Get<Category::Bool>() ? "true" : "false";
		case Category::Int64:
			return std::to_string(Get<Category::Int64>());
		case Category::UInt64:
			return std::to_string(Get<Category::UInt64>());
		case Category::Float64:
			return std::to_string(Get<Category::Float64>());
		case Category::Array:
		{
			utf8 str = "array [";
			auto &array = Get<Category::Array>();

			if (array.size() > 0)
				str += array[0].to_string();

			for (size_t i = 1; i < array.size(); ++i)
				str += ", " + array[i].to_string();

			return str + "]";
		}
		case Category::List:
		{
			utf8 str = "list <";
			auto &array = Get<Category::List>();

			if (array.size() > 0)
				str += array[0].to_string();

			for (size_t i = 1; i < array.size(); ++i)
				str += ", " + array[i].to_string();

			return str + ">";
		}
		case Category::Set:
		{
			utf8 str = "set{";
			auto &set = Get<Category::Set>();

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
		case Category::Struct:
		{
			utf8 str = "struct{";
			auto &set = Get<Category::Struct>();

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
		case Category::Unicode:
			return '\"' + Get<Category::Unicode>() + '\"';
		case Category::Symbol:
			return "symbol\"" + Get<Category::Symbol>().GetFullName() + '\"';
		case Category::Expression:
			return "expression\"" + Get<Category::Expression>()->ToString() + '\"';
		case Category::Namespace:
			return Namespace(Get<Category::Namespace>()).to_string();
		case Category::Function:
			return Function(Get<Category::Function>()).to_string();
		case Category::Procedure:
			return Procedure(Get<Category::Procedure>()).to_string();
		case Category::InstanceWithCanonical:
		{
			auto &canonical = Get<Category::InstanceWithCanonical>();

			return canonical.Class.to_string() + '(' + canonical.Argument->to_string() + ')';
		}
		case Category::ReferencedTransient:
			// TODO: return std::to_string(const RemoteObject &obj)?
			// TODO: return Context::GetCurrent()->GetRemoteReference(Get<Catagory::ReferencedTransient>()).to_string();
			return "ReferencedTransient";
	}
}

bool ValueTryGetter<monostate>::operator()(const SymbolicObject &obj, monostate &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Unit:
			out = obj.Get<SymbolicObject::Category::Unit>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<nullptr_t>::operator()(const SymbolicObject &obj, nullptr_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Null:
			out = obj.Get<SymbolicObject::Category::Null>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<void>::operator()(const SymbolicObject &obj) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Unit:
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<bool>::operator()(const SymbolicObject &obj, bool &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Bool:
			out = obj.Get<SymbolicObject::Category::Bool>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<int64_t>::operator()(const SymbolicObject &obj, int64_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Int64:
			out = obj.Get<SymbolicObject::Category::Int64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<uint64_t>::operator()(const SymbolicObject &obj, uint64_t &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Int64:
		{
			auto val = obj.Get<SymbolicObject::Category::Int64>();

			if (val >= 0)
			{
				out = val;
				return true;
			}
			else
				return false;
		}
		case SymbolicObject::Category::UInt64:
			out = obj.Get<SymbolicObject::Category::UInt64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<double>::operator()(const SymbolicObject &obj, double &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Int64:
			out = obj.Get<SymbolicObject::Category::Int64>();
			return true;
		case SymbolicObject::Category::UInt64:
			out = obj.Get<SymbolicObject::Category::UInt64>();
			return true;
		case SymbolicObject::Category::Float64:
			out = obj.Get<SymbolicObject::Category::Float64>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<SymbolicStruct>::operator()(const SymbolicObject &obj, SymbolicStruct &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Struct:
			out = obj.Get<SymbolicObject::Category::Struct>();
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<Namespace>::operator()(const SymbolicObject &obj, Namespace &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Namespace:
			out = Namespace(obj.Get<SymbolicObject::Category::Namespace>());
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<Function>::operator()(const SymbolicObject &obj, Function &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Function:
			out = Function(obj.Get<SymbolicObject::Category::Function>());
			return true;
		default:
			return false;
	}
}

bool ValueTryGetter<Procedure>::operator()(const SymbolicObject &obj, Procedure &out) const
{
	switch (obj.GetCatagory())
	{
		case SymbolicObject::Category::Procedure:
			out = Procedure(obj.Get<SymbolicObject::Category::Procedure>());
			return true;
		default:
			return false;
	}
}
