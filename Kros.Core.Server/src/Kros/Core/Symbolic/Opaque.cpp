#include "Opaque.hpp"

#include <map>
#include <unordered_map>
#include <random>
#include <boost/interprocess/mapped_region.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	unordered_map<OpaqueId, Opaque*> gOpaques;

	uint64_t GetRandomNumber(size_t min, size_t max)
	{
		random_device r;
		uniform_int_distribution<uint64_t> dist { 0, max };

		return dist(r);
	}

	OpaqueId MakeId(const void* ptr)
	{
		static const uint64_t pageSize = boost::interprocess::mapped_region::get_page_size();
		static const uint64_t pageCount = (numeric_limits<uint64_t>::max() / pageSize) + 1;

		static const uint64_t pageIndexOffset = GetRandomNumber(0, pageCount - 1);

		const uint64_t address = uint64_t(ptr);
		const uint64_t pageIndex = address / pageSize;
		const uint64_t offset = address % pageSize;

		return pageSize * ((pageIndex + pageIndexOffset) % pageCount) + offset;
	}
}

struct Opaque::InitializationState
{
	map<OpaqueClass, Object> InitializationArgumentsByClass;
};

Opaque* Opaque::Get(OpaqueId id)
{
	return gOpaques.at(id);
}

Opaque::Opaque(OpaqueClass class_) :
	mId(MakeId(this)),
	mClass(move(class_))
{
	gOpaques.emplace(mId, this);
}

Opaque::Opaque(uninitialized_class_t class_) :
	mId(MakeId(this)),
	mClass(nullptr),
	mInitializationState(make_unique<InitializationState>())
{
	gOpaques.emplace(mId, this);
}

Opaque::~Opaque()
{
	gOpaques.erase(mId);
}

const OpaqueClass& Opaque::GetClass() const
{
	// TODO: Throw exception if initialization is incomplete?
	return mClass;
}

bool Opaque::GetIsInitialized(OpaqueClass class_) const
{
	if (mInitializationState)
		return mInitializationState->InitializationArgumentsByClass.count(class_);
	else
		return GetClass().SubtypeOf(class_);
}
