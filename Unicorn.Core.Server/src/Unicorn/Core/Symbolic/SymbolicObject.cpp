#include "SymbolicObject.hpp"

#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic;

SymbolicObject::SymbolicObject(const SymbolicObject &obj) :
	mVariant(obj.mVariant)
{
}

SymbolicObject::SymbolicObject(SymbolicObject &&obj) :
	mVariant(std::move(obj.mVariant))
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

SymbolicObject::SymbolicObject(int64_t obj) :
	mVariant(int64_t(obj))
{
}

SymbolicObject::SymbolicObject(uint64_t obj) :
	mVariant((obj <= std::numeric_limits<int64_t>::max()) ? int64_t(obj) : uint64_t(obj))
{
}

SymbolicObject::SymbolicObject(double obj) :
	mVariant(obj)
{
}

bool SymbolicObject::operator==(const SymbolicObject &rhs) const
{
	if (Index() != rhs.Index())
		return false;
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				return Get<detail::Catagory::Null>() == rhs.Get<detail::Catagory::Null>();
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() == rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() == rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() == rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() == rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() == rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() == rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() == rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() == rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() == rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() == rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() == rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() == rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() == rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() == rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() == rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

bool SymbolicObject::operator!=(const SymbolicObject &rhs) const
{
	if (Index() != rhs.Index())
		return true;
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				return Get<detail::Catagory::Null>() != rhs.Get<detail::Catagory::Null>();
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() != rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() != rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() != rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() != rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() != rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() != rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() != rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() != rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() != rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() != rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() != rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() != rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() != rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() != rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() != rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

bool SymbolicObject::operator<(const SymbolicObject &rhs) const
{
	if (Index() != rhs.Index())
		return (Index() < rhs.Index());
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				//return Get<detail::Catagory::Null>() < rhs.Get<detail::Catagory::Null>();
				return false;
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() < rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() < rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() < rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() < rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() < rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() < rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() < rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() < rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() < rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() < rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() < rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() < rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() < rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() < rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() < rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

bool SymbolicObject::operator>(const SymbolicObject &rhs) const
{
	if (Index() != rhs.Index())
		return (Index() > rhs.Index());
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				//return Get<detail::Catagory::Null>() > rhs.Get<detail::Catagory::Null>();
				return false;
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() > rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() > rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() > rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() > rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() > rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() > rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() > rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() > rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() > rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() > rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() > rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() > rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() > rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() > rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() > rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

bool SymbolicObject::operator<=(const SymbolicObject &rhs) const
{
	if (mVariant.index() != rhs.mVariant.index())
		return (mVariant.index() <= rhs.mVariant.index());
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				//return Get<detail::Catagory::Null>() <= rhs.Get<detail::Catagory::Null>();
				return true;
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() <= rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() <= rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() <= rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() <= rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() <= rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() <= rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() <= rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() <= rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() <= rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() <= rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() <= rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() <= rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() <= rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() <= rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() <= rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

bool SymbolicObject::operator>=(const SymbolicObject &rhs) const
{
	if (Index() != rhs.Index())
		return (Index() >= rhs.Index());
	else
	{
		switch (Index())
		{
			case detail::Catagory::Null:
				//return Get<detail::Catagory::Null>() >= rhs.Get<detail::Catagory::Null>();
				return true;
			case detail::Catagory::Unit:
				return Get<detail::Catagory::Unit>() >= rhs.Get<detail::Catagory::Unit>();
			case detail::Catagory::Bool:
				return Get<detail::Catagory::Bool>() >= rhs.Get<detail::Catagory::Bool>();
			case detail::Catagory::Int64:
				return Get<detail::Catagory::Int64>() >= rhs.Get<detail::Catagory::Int64>();
			case detail::Catagory::UInt64:
				return Get<detail::Catagory::UInt64>() >= rhs.Get<detail::Catagory::UInt64>();
			case detail::Catagory::Float64:
				return Get<detail::Catagory::Float64>() >= rhs.Get<detail::Catagory::Float64>();
			case detail::Catagory::Array:
				return Get<detail::Catagory::Array>() >= rhs.Get<detail::Catagory::Array>();
			case detail::Catagory::List:
				return Get<detail::Catagory::List>() >= rhs.Get<detail::Catagory::List>();
			case detail::Catagory::Set:
				return Get<detail::Catagory::Set>() >= rhs.Get<detail::Catagory::Set>();
			case detail::Catagory::Struct:
				return Get<detail::Catagory::Struct>() >= rhs.Get<detail::Catagory::Struct>();
			case detail::Catagory::Unicode:
				return Get<detail::Catagory::Unicode>() >= rhs.Get<detail::Catagory::Unicode>();
			case detail::Catagory::Symbol:
				return Get<detail::Catagory::Symbol>() >= rhs.Get<detail::Catagory::Symbol>();
			case detail::Catagory::Expression:
				return Get<detail::Catagory::Expression>() >= rhs.Get<detail::Catagory::Expression>();
			case detail::Catagory::Type:
				return Get<detail::Catagory::Type>() >= rhs.Get<detail::Catagory::Type>();
			case detail::Catagory::InstanceWithCanonical:
				return Get<detail::Catagory::InstanceWithCanonical>() >= rhs.Get<detail::Catagory::InstanceWithCanonical>();
			case detail::Catagory::ReferencedTransient:
				return Get<detail::Catagory::ReferencedTransient>() >= rhs.Get<detail::Catagory::ReferencedTransient>();
		}

		// TODO: Throw Exception
	}
}

size_t SymbolicObject::hash_code() const
{
	auto catagory = Index();

	switch (catagory)
	{
		case detail::Catagory::Null:
			return combined_hash(catagory, Get<detail::Catagory::Null>());
		case detail::Catagory::Unit:
			return combined_hash(catagory, Get<detail::Catagory::Unit>());
		case detail::Catagory::Bool:
			return combined_hash(catagory, Get<detail::Catagory::Bool>());
		case detail::Catagory::Int64:
			return combined_hash(catagory, Get<detail::Catagory::Int64>());
		case detail::Catagory::UInt64:
			return combined_hash(catagory, Get<detail::Catagory::UInt64>());
		case detail::Catagory::Float64:
			return combined_hash(catagory, Get<detail::Catagory::Float64>());
		case detail::Catagory::Array:
			// TODO:
			return 0;
		case detail::Catagory::List:
			// TODO:
			return 0;
		case detail::Catagory::Set:
			// TODO:
			return 0;
		case detail::Catagory::Struct:
			// TODO:
			return 0;
		case detail::Catagory::Unicode:
			return combined_hash(catagory, Get<detail::Catagory::Unicode>());
		case detail::Catagory::Symbol:
			return combined_hash(catagory, Get<detail::Catagory::Symbol>());
		case detail::Catagory::Expression:
			return combined_hash(catagory, Get<detail::Catagory::Expression>());
		case detail::Catagory::Type:
			return combined_hash(catagory, Get<detail::Catagory::Type>());
		case detail::Catagory::InstanceWithCanonical:
			return combined_hash(catagory, Get<detail::Catagory::InstanceWithCanonical>());
		case detail::Catagory::ReferencedTransient:
			return combined_hash(catagory, Get<detail::Catagory::ReferencedTransient>());
	}
}
