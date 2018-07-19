#ifndef Unicorn_Aux_X11_detail_ObjectManager_hpp
#define Unicorn_Aux_X11_detail_ObjectManager_hpp

#include <unordered_map>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace detail
{
	template <typename Object>
	class ObjectManager
	{
		public:
			ObjectManager();
		protected:
			Object *GetObject(uint32_t id) const;
			void AddObject(Object *object);

			template <typename T = Object, typename... Args>
			T *CreateObject(Args&&... args);
		private:
			uint32_t mNextId;
			std::unordered_map<uint32_t, Object*> mObjectsById;

			void FindNextId();
	};

	template <typename Object>
	ObjectManager<Object>::ObjectManager() :
		mNextId(1)
	{
	}

	template <typename Object>
	Object *ObjectManager<Object>::GetObject(uint32_t id) const
	{
		return mObjectsById.at(id);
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

		while (mObjectsById.count(mNextId) || (mNextId == 0))
			++mNextId;
	}
}
}
}
}

#endif
