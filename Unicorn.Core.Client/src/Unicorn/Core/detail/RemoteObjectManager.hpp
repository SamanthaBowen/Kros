#ifndef Unicorn_Core_detail_RemoteObjectManager_hpp
#define Unicorn_Core_detail_RemoteObjectManager_hpp

#include <memory>
#include <unordered_map>
#include <boost/endian/conversion.hpp>

#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteObject;

	namespace CurrentContext
	{
		std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference reference);
		RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
	}

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder>
		class RemoteObjectCodec;

		template <boost::endian::order EncodedOrder>
		class UniqueCodec;
	}
	}

	namespace detail
	{
		class RemoteObjectManager
		{
			friend class Core::RemoteObject;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::RemoteObjectCodec;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::UniqueCodec;

			friend std::shared_ptr<RemoteObject> CurrentContext::GetRemoteObject(RemoteReference reference);
			friend RemoteReference CurrentContext::GetRemoteReference(const std::shared_ptr<RemoteObject> &object);

			private:
				static RemoteObjectManager &GetInstance();

				RemoteReference GetReference(const std::shared_ptr<RemoteObject> &object);

				std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mUsingObjects;
				std::shared_ptr<RemoteObject> Use(RemoteReference reference);
				void Unuse(RemoteReference reference);

				template <typename T>
				std::shared_ptr<T> UseSpecific(RemoteReference reference);

				// TODO: std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mRemotelyUsedObjects;
				RemoteReference Host(const std::shared_ptr<RemoteObject> &object);
				// TODO: void Unhost(RemoteReference reference);
		};

		template <typename T>
		std::shared_ptr<T> RemoteObjectManager::UseSpecific(RemoteReference reference)
		{
			// TODO: Shared Lock

			if (mUsingObjects.count(reference) > 0)
			{
				if (auto object = mUsingObjects.at(reference).lock())
					return std::static_pointer_cast<T>(object);
			}

			{
				// TODO: Unique Lock

				auto obj = std::shared_ptr<T>(new T(reference));
				mUsingObjects.emplace(reference, obj);
				return obj;
			}
		}
	}
}
}

#endif
