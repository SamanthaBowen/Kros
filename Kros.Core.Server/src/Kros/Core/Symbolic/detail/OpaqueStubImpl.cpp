#include "OpaqueStubImpl.hpp"

#include <map>
#include <unordered_map>
#include <random>
#include <boost/interprocess/mapped_region.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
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

struct OpaqueStubImpl::InitializationState
{
	map<OpaqueClass, Object> InitializationArgumentsByClass;
};

OpaqueStubImpl::OpaqueStubImpl(OpaqueClass class_) :
	mId(MakeId(this)),
	mClass(move(class_))
{
}

OpaqueStubImpl::OpaqueStubImpl(uninitialized_class_t class_) :
	mId(MakeId(this)),
	mClass(nullptr),
	mInitializationState(make_unique<InitializationState>())
{
}

OpaqueStubImpl::~OpaqueStubImpl()
{
}

const OpaqueClass& OpaqueStubImpl::GetClass() const
{
	return mClass;
}

bool OpaqueStubImpl::GetIsInitialized(OpaqueClass class_) const
{
	if (mInitializationState)
		return mInitializationState->InitializationArgumentsByClass.count(class_);
	else
		return GetClass().SubtypeOf(class_);
}
