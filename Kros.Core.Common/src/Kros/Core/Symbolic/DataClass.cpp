#include "DataClass.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include "Kros/Core/Symbolic/Object.hpp"

#include "Standard/Standard.hpp"
#include "detail/DataClassImpl.hpp"
#include "detail/SymbolicTraits.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	shared_mutex gMutex;
	// TODO: Replace with something like tbb::concurrent_unordered_map?
	unordered_map<Object, weak_ptr<DataClassImpl>> gImpls;

	shared_ptr<DataClassImpl> FindImpl(const Object& obj)
	{
		const auto iter = gImpls.find(obj);
		if (iter != gImpls.end())
		{
			if (auto impl = iter->second.lock())
				return impl;
		}

		return nullptr;
	}

	shared_ptr<DataClassImpl> GetImpl(const Object& obj)
	{
		{
			shared_lock lk { gMutex };

			if (auto impl = FindImpl(obj))
				return impl;
		}

		shared_ptr<DataClassImpl> impl;

		{
			unique_lock lk { gMutex };

			// HACK: We have have check again in case two threads try and fail at the same time.
			impl = FindImpl(obj);
			if (impl)
				return impl;

			impl = make_shared<DataClassImpl>(obj);
			gImpls.erase(obj);
			gImpls.emplace(obj, impl);
		}

		return impl;
	}
}

DataClass SymbolicTraits<DataClass>::FromData(ObjectDataView data)
{
	return DataClass(SymbolicTraits<Object>::FromData(data));
}

ObjectData SymbolicTraits<DataClass>::ToData(const DataClass& obj)
{
	return SymbolicTraits<Object>::ToData((Object)obj);
}

FiatDataClass DataClass::GetSymbolicType()
{
	return Standard::DataClass::value();
}

DataClass::DataClass(const Object& other) :
	mImpl(GetImpl(other))
{
}

DataClass::~DataClass()
{
	// TODO: Clean cache if needed.
}

DataClass::operator Object() const
{
	return mImpl->Key;
}

DataClass::operator FiatDataClass() const
{
	return object_cast<FiatDataClass>((Object)(*this));
}

string DataClass::to_string() const
{
	return mImpl->String;
}

int DataClass::arbitrary_compare(const DataClass& rhs) const
{
	if (mImpl == rhs.mImpl)
		return 0;
	else
		return mImpl->Key.arbitrary_compare(rhs.mImpl->Key);
}

bool DataClass::IsFiatDataClass() const
{
	return Object(*this).Is(FiatDataClass::GetSymbolicType());
}

bool DataClass::SubtypeOf(const ConceptClass& type) const
{
	// TODO: Cache indirect bases.
	for (const auto &directConceptBase : GetInfo().DirectConceptBases)
	{
		if (directConceptBase.SubtypeOf(type))
			return true;
	}

	return false;
}

bool DataClass::SubtypeOf(const DataClass& type) const
{
	// TODO: Implement bases.

	return *this == type;
}

const DataClassInfo& DataClass::GetInfo() const
{
	return mImpl->Info;
}
