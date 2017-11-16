#ifndef Unicorn_Core_detail_RemoteObjectManager_hpp
#define Unicorn_Core_detail_RemoteObjectManager_hpp

#include <unordered_map>
#include <boost/endian/conversion.hpp>

#include "Unicorn/Core/RemoteReference.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;
	class RemoteObject;

	namespace Symbolic
	{
		class Namespace;
		class Function;
		class Procedure;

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
			friend class Core::Context;
			friend class Core::RemoteObject;
			friend class Symbolic::Namespace;
			friend class Symbolic::Function;
			friend class Symbolic::Procedure;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::RemoteObjectCodec;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::UniqueCodec;

			private:
				RemoteReference GetReference(const std::shared_ptr<RemoteObject> &obj);

				std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mGivenObjects;
				RemoteReference Give(const std::shared_ptr<RemoteObject> &obj);
				void Free(RemoteReference ref);

				std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mHostedObjects;
				// TODO: void Unhost(RemoteReference ref);
				std::shared_ptr<RemoteObject> Share(RemoteReference ref);

				template <typename T>
				std::shared_ptr<T> ShareSpecific(RemoteReference ref);
		};

		template <typename T>
		std::shared_ptr<T> RemoteObjectManager::ShareSpecific(RemoteReference ref)
		{
			return std::static_pointer_cast<T>(Share(ref));
		}
	}
}
}

#endif
