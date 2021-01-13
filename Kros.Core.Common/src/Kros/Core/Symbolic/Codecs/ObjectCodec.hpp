#ifndef Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp

#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;

	namespace Symbolic
	{
	namespace Codecs
	{
		template <boost::endian::order EncodedOrder>
		class RemoteObjectCodec;

		template <boost::endian::order EncodedOrder = boost::endian::order::native, typename RemoteObjectCodecT = RemoteObjectCodec<EncodedOrder>>
		class ObjectCodec
		{
			public:
				constexpr ObjectCodec() = default;
				constexpr ObjectCodec(const ObjectCodec &other) = default;
				constexpr ObjectCodec(ObjectCodec &&other) = default;

				template <typename U, typename In>
				U Read(In &in) const;

				size_t GetWriteSize(const SymbolicObject &obj) const;

				template <typename Out>
				void Write(const SymbolicObject &obj, Out &out) const;
			private:
				using Array = SymbolicObject::PseudoArray<std::vector<SymbolicObject>>;
		};

		ObjectCodec() -> ObjectCodec<boost::endian::order::native, RemoteObjectCodec<boost::endian::order::native>>;
	}
	}
}
}

#include "ObjectCategory.hpp"
#include "PrimitiveCodec.hpp"
#include "RuntimeLengthArrayCodec.hpp"
#include "ListCodec.hpp"
#include "UniqueCodec.hpp"
#include "StructCodec.hpp"
#include "Utf8Codec.hpp"
#include "SymbolCodec.hpp"
#include "ExpressionCodec.hpp"
#include "CanonicalCodec.hpp"

// #include "RemoteObjectCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
	template <typename U, typename In>
	inline U ObjectCodec<EncodedOrder, RemoteObjectCodecT>::Read(In &in) const
	{
		auto category = PrimitiveCodec<uint8_t>().Read<ObjectCategory>(in);

		switch (category)
		{
			case ObjectCategory::Null:
				return U(SymbolicObject(nullptr));
			case ObjectCategory::Unit:
				return U(SymbolicObject(std::monostate()));
			case ObjectCategory::Bool:
				return U(PrimitiveCodec<bool, EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::Int64:
				return U(PrimitiveCodec<int64_t, EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::UInt64:
				return U(PrimitiveCodec<uint64_t, EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::Float64:
				return U(PrimitiveCodec<double, EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::Unicode:
				return U(Utf8Codec<PrimitiveCodec<size_t, EncodedOrder>>().template Read<SymbolicObject>(in));
			case ObjectCategory::Array:
			{
				size_t length = PrimitiveCodec<size_t, EncodedOrder>().template Read<size_t>(in);
				return U(SymbolicObject(Array(RuntimeLengthArrayCodec<ObjectCodec<EncodedOrder>>(*this, length).template Read<std::vector<SymbolicObject>>(in))));
			}
			case ObjectCategory::List:
				return U(SymbolicObject(ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).template Read<std::vector<SymbolicObject>>(in)));
			case ObjectCategory::Set:
				return U(SymbolicObject(ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).template Read<std::set<SymbolicObject>>(in)));
			case ObjectCategory::Struct:
				return U(StructCodec<EncodedOrder>(SymbolCodec<EncodedOrder>(), *this).template Read<SymbolicObject>(in));
			case ObjectCategory::Symbol:
				return U(SymbolCodec<EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::Expression:
				return U(ExpressionCodec<EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::Namespace:
				return U(SymbolicObject(UniqueCodec<EncodedOrder>().template Read<Namespace>(in)));
			case ObjectCategory::Function:
				return U(SymbolicObject(UniqueCodec<EncodedOrder>().template Read<Function>(in)));
			case ObjectCategory::Procedure:
				return U(SymbolicObject(UniqueCodec<EncodedOrder>().template Read<Procedure>(in)));
			case ObjectCategory::InstanceWithCanonical:
				return U(CanonicalCodec<EncodedOrder>().template Read<SymbolicObject>(in));
			case ObjectCategory::ReferencedTransient:
				return U(RemoteObjectCodecT().template Read<SymbolicObject>(in));
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}

	template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
	inline size_t ObjectCodec<EncodedOrder, RemoteObjectCodecT>::GetWriteSize(const SymbolicObject &obj) const
	{
		size_t writeSize = PrimitiveCodec<uint8_t>::GetWriteSize();

		switch (SymbolicObject(obj).GetCatagory())
		{
			case SymbolicObject::Category::Null:
			case SymbolicObject::Category::Unit:
				break;
			case SymbolicObject::Category::Bool:
				writeSize += PrimitiveCodec<bool, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Bool>());
				break;
			case SymbolicObject::Category::Int64:
				writeSize += PrimitiveCodec<int64_t, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Int64>());
				break;
			case SymbolicObject::Category::UInt64:
				writeSize += PrimitiveCodec<uint64_t, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::UInt64>());
				break;
			case SymbolicObject::Category::Float64:
				writeSize += PrimitiveCodec<double, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Float64>());
				break;
			case SymbolicObject::Category::Unicode:
				writeSize += Utf8Codec<PrimitiveCodec<size_t, EncodedOrder>>().GetWriteSize(obj.Get<SymbolicObject::Category::Unicode>());
				break;
			case SymbolicObject::Category::Array:
			{
				auto &objAsArray = obj.Get<SymbolicObject::Category::Array>();

				writeSize += PrimitiveCodec<size_t, EncodedOrder>::GetWriteSize();
				writeSize += RuntimeLengthArrayCodec<ObjectCodec<EncodedOrder>>(*this, objAsArray.size()).GetWriteSize(objAsArray);
			}
			break;
			case SymbolicObject::Category::List:
				writeSize += ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).GetWriteSize(obj.Get<SymbolicObject::Category::List>());
				break;
			case SymbolicObject::Category::Set:
				writeSize += ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).GetWriteSize(obj.Get<SymbolicObject::Category::Set>());
				break;
			case SymbolicObject::Category::Struct:
				writeSize += StructCodec<EncodedOrder>(SymbolCodec<EncodedOrder>(), *this).GetWriteSize(obj.Get<SymbolicObject::Category::Struct>());
				break;
			case SymbolicObject::Category::Symbol:
				writeSize += SymbolCodec<EncodedOrder>::GetWriteSize();
				break;
			case SymbolicObject::Category::Expression:
				writeSize += ExpressionCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Expression>());
				break;
			case SymbolicObject::Category::Namespace:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Namespace>());
				break;
			case SymbolicObject::Category::Function:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Function>());
				break;
			case SymbolicObject::Category::Procedure:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::Procedure>());
				break;
			case SymbolicObject::Category::InstanceWithCanonical:
				writeSize += CanonicalCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Category::InstanceWithCanonical>());
				break;
			case SymbolicObject::Category::ReferencedTransient:
				writeSize += RemoteObjectCodecT::GetWriteSize();
				break;
		}

		return writeSize;
	}

	template <boost::endian::order EncodedOrder, typename RemoteObjectCodecT>
	template <typename Out>
	inline void ObjectCodec<EncodedOrder, RemoteObjectCodecT>::Write(const SymbolicObject &obj, Out &out) const
	{
		switch (obj.GetCatagory())
		{
			case SymbolicObject::Category::Null:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Null), out);
				break;
			case SymbolicObject::Category::Unit:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Unit), out);
				break;
			case SymbolicObject::Category::Bool:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Bool), out);
				PrimitiveCodec<bool, EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Bool>(), out);
				break;
			case SymbolicObject::Category::Int64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Int64), out);
				PrimitiveCodec<int64_t, EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Int64>(), out);
				break;
			case SymbolicObject::Category::UInt64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::UInt64), out);
				PrimitiveCodec<uint64_t, EncodedOrder>().Write(obj.Get<SymbolicObject::Category::UInt64>(), out);
				break;
			case SymbolicObject::Category::Float64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Float64), out);
				PrimitiveCodec<double, EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Float64>(), out);
				break;
			case SymbolicObject::Category::Unicode:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Unicode), out);
				Codecs::Utf8Codec<PrimitiveCodec<size_t, EncodedOrder>>().Write(obj.Get<SymbolicObject::Category::Unicode>(), out);
				break;
			case SymbolicObject::Category::Array:
			{
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Array), out);
				auto &objAsArray = obj.Get<SymbolicObject::Category::Array>();

				PrimitiveCodec<size_t, EncodedOrder>().Write(objAsArray.size(), out);
				RuntimeLengthArrayCodec<ObjectCodec<EncodedOrder>>(*this, objAsArray.size()).Write(objAsArray, out);
			}
			break;
			case SymbolicObject::Category::List:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::List), out);
				ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).Write(obj.Get<SymbolicObject::Category::List>(), out);
				break;
			case SymbolicObject::Category::Set:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Set), out);
				ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).Write(obj.Get<SymbolicObject::Category::Set>(), out);
				break;
			case SymbolicObject::Category::Struct:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Struct), out);
				StructCodec<EncodedOrder>(SymbolCodec<EncodedOrder>(), *this).Write(obj.Get<SymbolicObject::Category::Struct>(), out);
				break;
			case SymbolicObject::Category::Symbol:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Symbol), out);
				SymbolCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Symbol>(), out);
				break;
			case SymbolicObject::Category::Expression:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Expression), out);
				ExpressionCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Expression>(), out);
				break;
			case SymbolicObject::Category::Namespace:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Namespace), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Namespace>(), out);
				break;
			case SymbolicObject::Category::Function:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Function), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Function>(), out);
				break;
			case SymbolicObject::Category::Procedure:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Procedure), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::Procedure>(), out);
				break;
			case SymbolicObject::Category::InstanceWithCanonical:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::InstanceWithCanonical), out);
				CanonicalCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Category::InstanceWithCanonical>(), out);
				break;
			case SymbolicObject::Category::ReferencedTransient:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::ReferencedTransient), out);
				RemoteObjectCodecT().Write(obj.Get<SymbolicObject::Category::ReferencedTransient>(), out);
				break;
		}
	}
}
}
}
}

#endif
