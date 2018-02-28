#ifndef Unicorn_Core_detail_RemoteObjectManager_hpp
#define Unicorn_Core_detail_RemoteObjectManager_hpp

#include <memory>
#include <unordered_map>
#include <boost/endian/conversion.hpp>

#include "Unicorn/Core/RemoteObject.hpp"
#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"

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
		namespace detail
		{
			class NamespaceImpl;
			class LocalFunctionImpl;
			class LocalProcedureImpl;
		}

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
			friend class Symbolic::detail::NamespaceImpl;
			friend class Symbolic::detail::LocalFunctionImpl;
			friend class Symbolic::detail::LocalProcedureImpl;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::RemoteObjectCodec;

			template <boost::endian::order EncodedOrder>
			friend class Symbolic::Codecs::UniqueCodec;

			friend std::shared_ptr<RemoteObject> CurrentContext::GetRemoteObject(RemoteReference reference);
			friend RemoteReference CurrentContext::GetRemoteReference(const std::shared_ptr<RemoteObject> &object);

			private:
				enum class PseudoClass
				{
					NamespaceImpl = 0,
					FunctionImpl = 1,
					ProcedureImpl = 2,
				};

				static RemoteObjectManager &GetInstance();

				Symbolic::Namespace mPseudoClassNamespace;
				Symbolic::Namespace mPseudoClassFunction;
				Symbolic::Namespace mPseudoClassProcedure;

				RemoteObjectManager();

				RemoteReference GetReference(const std::shared_ptr<RemoteObject> &object);
				RemoteReference Allocate(const Symbolic::Namespace &class_);
				Symbolic::Namespace GetPseudoClass(PseudoClass pseudoClass);

				std::unordered_map<RemoteReference, std::weak_ptr<RemoteObject>> mUsingObjects;
				std::shared_ptr<RemoteObject> Use(RemoteReference reference);
				void Unuse(RemoteReference reference);

				RemoteReference GetNamespaceReference(const Symbolic::Expressions::Expression &identifier);

				std::shared_ptr<Symbolic::detail::NamespaceImpl> UseNamespace(RemoteReference reference);
				std::shared_ptr<Symbolic::detail::FunctionImpl> UseFunction(RemoteReference reference);
				std::shared_ptr<Symbolic::detail::ProcedureImpl> UseProcedure(RemoteReference reference);

				// TODO: std::unordered_map<RemoteReference, std::shared_ptr<RemoteObject>> mRemotelyUsedObjects;
				RemoteReference Host(const std::shared_ptr<RemoteObject> &object);
				// TODO: void Unhost(RemoteReference ref);
		};
	}
}
}

#endif
