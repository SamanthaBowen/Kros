#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncImpl_hpp

#include <functional>

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

namespace Kros::Core
{
	class Runtime;
}

namespace Kros::Core::detail
{
	class OpaqueClassImpl;

	class OpaqueProcFuncImpl :
		public Opaque
	{
		friend Runtime;
		friend OpaqueClassImpl;

		public:
			struct SelfReferentialTag_t {};
			inline static constexpr const SelfReferentialTag_t SelfReferentialTag {};

			using direct_bases = std::tuple<Opaque>;

			static OpaqueClass symbolic_type();

			OpaqueProcFuncImpl(std::function<Object(const Object&)> implementation);
			OpaqueProcFuncImpl(SelfReferentialTag_t tag, std::function<Object(OpaqueProc)> selfReferentialImplementation);

			Object ApplyAndInvoke(const Object& argument) const;
		private:
			std::function<Object(const Object&)> mImplementation;

			OpaqueProcFuncImpl(OpaqueClass class_, std::function<Object(const Object&)> implementation);
			OpaqueProcFuncImpl(OpaqueStub stub, SelfReferentialTag_t tag, std::function<Object(OpaqueProc)> selfReferentialImplementation);
	};
}

#endif
