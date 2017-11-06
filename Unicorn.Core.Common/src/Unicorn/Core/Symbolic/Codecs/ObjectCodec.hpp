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
			case SymbolicObject::Catagory::Null:
			case SymbolicObject::Catagory::Unit:
				break;
			case SymbolicObject::Catagory::Bool:
				writeSize += PrimitiveCodec<bool, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Bool>());
				break;
			case SymbolicObject::Catagory::Int64:
				writeSize += PrimitiveCodec<int64_t, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Int64>());
				break;
			case SymbolicObject::Catagory::UInt64:
				writeSize += PrimitiveCodec<uint64_t, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::UInt64>());
				break;
			case SymbolicObject::Catagory::Float64:
				writeSize += PrimitiveCodec<double, EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Float64>());
				break;
			case SymbolicObject::Catagory::Unicode:
				writeSize += Utf8Codec<PrimitiveCodec<size_t, EncodedOrder>>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Unicode>());
				break;
			case SymbolicObject::Catagory::Array:
			{
				auto &objAsArray = obj.Get<SymbolicObject::Catagory::Array>();

				writeSize += PrimitiveCodec<size_t, EncodedOrder>::GetWriteSize();
				writeSize += RuntimeLengthArrayCodec<ObjectCodec<EncodedOrder>>(*this, objAsArray.size()).GetWriteSize(objAsArray);
			}
			break;
			case SymbolicObject::Catagory::List:
				writeSize += ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).GetWriteSize(obj.Get<SymbolicObject::Catagory::List>());
				break;
			case SymbolicObject::Catagory::Set:
				writeSize += ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).GetWriteSize(obj.Get<SymbolicObject::Catagory::Set>());
				break;
			case SymbolicObject::Catagory::Struct:
				writeSize += StructCodec<EncodedOrder>(SymbolCodec<EncodedOrder>(), *this).GetWriteSize(obj.Get<SymbolicObject::Catagory::Struct>());
				break;
			case SymbolicObject::Catagory::Symbol:
				writeSize += SymbolCodec<EncodedOrder>::GetWriteSize();
				break;
			case SymbolicObject::Catagory::Expression:
				writeSize += ExpressionCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Expression>());
				break;
			case SymbolicObject::Catagory::Namespace:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Namespace>());
				break;
			case SymbolicObject::Catagory::Function:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Function>());
				break;
			case SymbolicObject::Catagory::Procedure:
				writeSize += UniqueCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Procedure>());
				break;
			case SymbolicObject::Catagory::InstanceWithCanonical:
				writeSize += CanonicalCodec<EncodedOrder>().GetWriteSize(obj.Get<SymbolicObject::Catagory::InstanceWithCanonical>());
				break;
			case SymbolicObject::Catagory::ReferencedTransient:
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
			case SymbolicObject::Catagory::Null:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Null), out);
				break;
			case SymbolicObject::Catagory::Unit:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Unit), out);
				break;
			case SymbolicObject::Catagory::Bool:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Bool), out);
				PrimitiveCodec<bool, EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Bool>(), out);
				break;
			case SymbolicObject::Catagory::Int64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Int64), out);
				PrimitiveCodec<int64_t, EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Int64>(), out);
				break;
			case SymbolicObject::Catagory::UInt64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::UInt64), out);
				PrimitiveCodec<uint64_t, EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::UInt64>(), out);
				break;
			case SymbolicObject::Catagory::Float64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Float64), out);
				PrimitiveCodec<double, EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Float64>(), out);
				break;
			case SymbolicObject::Catagory::Unicode:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Unicode), out);
				Codecs::Utf8Codec<PrimitiveCodec<size_t, EncodedOrder>>().Write(obj.Get<SymbolicObject::Catagory::Unicode>(), out);
				break;
			case SymbolicObject::Catagory::Array:
			{
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Array), out);
				auto &objAsArray = obj.Get<SymbolicObject::Catagory::Array>();

				PrimitiveCodec<size_t, EncodedOrder>().Write(objAsArray.size(), out);
				RuntimeLengthArrayCodec<ObjectCodec<EncodedOrder>>(*this, objAsArray.size()).Write(objAsArray, out);
			}
			break;
			case SymbolicObject::Catagory::List:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::List), out);
				ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).Write(obj.Get<SymbolicObject::Catagory::List>(), out);
				break;
			case SymbolicObject::Catagory::Set:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Set), out);
				ListCodec<ObjectCodec<EncodedOrder>, PrimitiveCodec<size_t, EncodedOrder>>(*this).Write(obj.Get<SymbolicObject::Catagory::Set>(), out);
				break;
			case SymbolicObject::Catagory::Struct:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Struct), out);
				StructCodec<EncodedOrder>(SymbolCodec<EncodedOrder>(), *this).Write(obj.Get<SymbolicObject::Catagory::Struct>(), out);
				break;
			case SymbolicObject::Catagory::Symbol:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Symbol), out);
				SymbolCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Symbol>(), out);
				break;
			case SymbolicObject::Catagory::Expression:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Expression), out);
				ExpressionCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Expression>(), out);
				break;
			case SymbolicObject::Catagory::Namespace:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Namespace), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Namespace>(), out);
				break;
			case SymbolicObject::Catagory::Function:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Function), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Function>(), out);
				break;
			case SymbolicObject::Catagory::Procedure:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Procedure), out);
				UniqueCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::Procedure>(), out);
				break;
			case SymbolicObject::Catagory::InstanceWithCanonical:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::InstanceWithCanonical), out);
				CanonicalCodec<EncodedOrder>().Write(obj.Get<SymbolicObject::Catagory::InstanceWithCanonical>(), out);
				break;
			case SymbolicObject::Catagory::ReferencedTransient:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::ReferencedTransient), out);
				RemoteObjectCodecT().Write(obj.Get<SymbolicObject::Catagory::ReferencedTransient>(), out);
				break;
		}
	}
}
}
}
}

#endif
