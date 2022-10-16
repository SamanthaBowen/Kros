#ifndef Kros_Core_Symbolic_Opaque_hpp
#define Kros_Core_Symbolic_Opaque_hpp

#include <memory>

#include <Kros/Core/Symbolic/OpaqueClass.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueId.hpp>

namespace Kros::Core
{
	namespace detail
	{
		class OpaqueManager;
		class OpaqueClassImpl;
	}

	class Opaque :
		public std::enable_shared_from_this<Opaque>
	{
		friend detail::OpaqueManager;
		friend detail::OpaqueClassImpl;

		public:
			virtual ~Opaque();

			detail::OpaqueId GetId() const;
			const OpaqueClass& GetClass() const;
		protected:
			Opaque(OpaqueClass class_);
		private:
			struct InitializationState;

			static struct uninitialized_class_t {} uninitialized_class;

			static Opaque* Get(detail::OpaqueId id);

			detail::OpaqueId mId;
			OpaqueClass mClass;
			std::unique_ptr<InitializationState> mInitializationState;

			Opaque(uninitialized_class_t class_);
			void Initialize(OpaqueClass class_, Object argument);
			bool GetIsInitialized(OpaqueClass class_) const;
			void SetInitializationArgument(OpaqueClass class_, Object argument);
	};

	inline detail::OpaqueId Opaque::GetId() const
	{
		return mId;
	}
}

#endif
