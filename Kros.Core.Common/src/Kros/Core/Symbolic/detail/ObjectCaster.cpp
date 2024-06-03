#include "ObjectCaster.hpp"

#include "Serializer.hpp"
#include "SymbolicTraits.hpp"

#include <Kros/Core/Symbolic/Void.hpp>
#include <Kros/Core/Symbolic/FiatDataClass.hpp>
#include <Kros/Core/Symbolic/Lambda.hpp>
#include <Kros/Core/Symbolic/IntrinsicFuncs.hpp>
#include <Kros/Core/Symbolic/IntrinsicProcs.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassCreation.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProc.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace Kros::Core::detail
{
    // Basic
    template class ObjectCaster<Void, void>;
    template class ObjectCaster<bool, void>;
    template class ObjectCaster<int8_t, void>;
    template class ObjectCaster<int16_t, void>;
    template class ObjectCaster<int32_t, void>;
    template class ObjectCaster<int64_t, void>;
    template class ObjectCaster<uint8_t, void>;
    template class ObjectCaster<uint16_t, void>;
    template class ObjectCaster<uint32_t, void>;
    template class ObjectCaster<uint64_t, void>;

    // Fiat Objects
    template class ObjectCaster<FiatDataClass, void>;

    // Functions and Procedures
    template class ObjectCaster<Lambda, void>;
    template class ObjectCaster<IntrinsicFunc, void>;
    template class ObjectCaster<ReturnProc, void>;

    // Structures
    template class ObjectCaster<Struct, void>;

    // Opaques
    template class ObjectCaster<OpaqueStub, void>;
    template class ObjectCaster<OpaqueAccess, void>;
    template class ObjectCaster<std::shared_ptr<Opaque>, void>;
    template class ObjectCaster<OpaqueClassCreation, void>;
    template class ObjectCaster<OpaqueClassInfo, void>;
    template class ObjectCaster<OpaqueClassInit, void>;
    template class ObjectCaster<OpaqueProc, void>;
    template class ObjectCaster<OpaqueConstructor, void>;
    template class ObjectCaster<ConstructorInfo, void>;

    // Collections
    template class ObjectCaster<std::vector<Object>, void>;
    template class ObjectCaster<std::unordered_multiset<Object>, void>;

    // Reflection
    template class ObjectCaster<Symbol, void>;
    template class ObjectCaster<Interface, void>;
    template class ObjectCaster<Subsymbol, void>;
    template class ObjectCaster<InterfaceDefinition, void>;
    template class ObjectCaster<SymbolDefinition, void>;
    template class ObjectCaster<Expression, void>;
    template class ObjectCaster<Expressions::Access, void>;
    template class ObjectCaster<Expressions::Apply, void>;
    template class ObjectCaster<Expressions::Literal, void>;
    template class ObjectCaster<Expressions::Placeholder, void>;
    template class ObjectCaster<Expressions::ComposeLambda, void>;
    template class ObjectCaster<Expressions::ComposeList, void>;
    template class ObjectCaster<Expressions::ComposeStruct, void>;

    // Misc
    template class ObjectCaster<RootObject, void>;
}
