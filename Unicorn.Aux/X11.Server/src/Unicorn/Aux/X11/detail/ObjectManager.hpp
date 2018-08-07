#ifndef Unicorn_Aux_X11_detail_ObjectManager_hpp
#define Unicorn_Aux_X11_detail_ObjectManager_hpp

#include <unordered_map>

namespace Unicorn::Aux::X11::detail
{
	template <typename Object>
	class ObjectManager
	{
		public:
			ObjectManager(uint32_t lastReservedId);
		protected:
			bool TryGetObject(uint32_t id, Object *&out) const;
			void AddObject(Object *object);

			template <typename T = Object, typename... Args>
			T *CreateObject(Args&&... args);
		private:
			const uint32_t mLastReservedId;
			uint32_t mNextId;
			std::unordered_map<uint32_t, Object*> mObjectsById;

			void FindNextId();
	};

	template <typename Object>
	ObjectManager<Object>::ObjectManager(uint32_t lastReservedId) :
		mLastReservedId(lastReservedId),
		mNextId(mLastReservedId + 1)
	{
		mObjectsById.emplace(0, nullptr);

		for (uint32_t i = 1; i <= mLastReservedId; ++i)
			mObjectsById.emplace(i, nullptr);
	}

	template <typename Object>
	bool ObjectManager<Object>::TryGetObject(uint32_t id, Object *&out) const
	{
		if (mObjectsById.count(id))
		{
			out = mObjectsById.at(id);

			return (id == 0) or (mLastReservedId < id);
		}
		else
			return false;
	}

	template <typename Object>
	void ObjectManager<Object>::AddObject(Object *object)
	{
		mObjectsById.emplace(object->GetId(), object);

		if (object->GetId() == mNextId)
			FindNextId();
	}

	template <typename Object>
	template <typename T, typename... Args>
	T *ObjectManager<Object>::CreateObject(Args&&... args)
	{
		T *obj = new T(mNextId, std::forward<Args>(args)...);
		mObjectsById.emplace(obj->GetId(), obj);
		FindNextId();

		return obj;
	}

	template <typename Object>
	void ObjectManager<Object>::FindNextId()
	{
		++mNextId;

		if (mObjectsById.size() >= (std::numeric_limits<decltype(mNextId)>::max() - 1))
			throw std::logic_error("Too Many Objects");

		while (mObjectsById.count(mNextId) or (mNextId <= mLastReservedId))
			++mNextId;
	}
}

#endif
