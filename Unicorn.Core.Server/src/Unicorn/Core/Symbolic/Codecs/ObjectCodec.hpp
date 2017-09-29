#ifndef Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp
#define Unicorn_Core_Symbolic_Codecs_ObjectCodec_hpp

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	class ObjectCodec
	{
		public:
			explicit ObjectCodec(const std::shared_ptr<Context> &context);
			ObjectCodec(const ObjectCodec &other) = default;
			ObjectCodec(ObjectCodec &&other) = default;

			template <typename U, typename In>
			U Read(In &in) const;

			size_t GetWriteSize(const SymbolicObject &obj) const;

			template <typename Out>
			void Write(const SymbolicObject &obj, Out &out) const;
		private:
			using Array = SymbolicObject::PseudoArray<std::vector<SymbolicObject>>;

			std::shared_ptr<Context> mContext;
	};
}
}
}
}

#include "ObjectCategory.hpp"
#include "PrimitiveCodec.hpp"
#include "RuntimeLengthArrayCodec.hpp"
#include "ListCodec.hpp"
#include "StructCodec.hpp"
#include "Utf8Codec.hpp"
#include "SymbolCodec.hpp"
#include "ExpressionCodec.hpp"
#include "CanonicalCodec.hpp"
#include "RemoteObjectCodec.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	inline ObjectCodec::ObjectCodec(const std::shared_ptr<Context> &context) :
		mContext(context)
	{
	}

	template <typename U, typename In>
	inline U ObjectCodec::Read(In &in) const
	{
		auto category = PrimitiveCodec<uint8_t>().Read<ObjectCategory>(in);

		switch (category)
		{
			case ObjectCategory::Null:
				return U(SymbolicObject(nullptr));
			case ObjectCategory::Unit:
				return U(SymbolicObject(std::monostate()));
			case ObjectCategory::Bool:
				return U(PrimitiveCodec<bool>().Read<SymbolicObject>(in));
			case ObjectCategory::Int64:
				return U(PrimitiveCodec<int64_t>().Read<SymbolicObject>(in));
			case ObjectCategory::UInt64:
				return U(PrimitiveCodec<uint64_t>().Read<SymbolicObject>(in));
			case ObjectCategory::Float64:
				return U(PrimitiveCodec<double>().Read<SymbolicObject>(in));
			case ObjectCategory::Unicode:
				return U(Utf8Codec<PrimitiveCodec<size_t>>().Read<SymbolicObject>(in));
			case ObjectCategory::Array:
			{
				size_t length = PrimitiveCodec<size_t>().Read<size_t>(in);
				return U(SymbolicObject(Array(RuntimeLengthArrayCodec<ObjectCodec>(*this, length).Read<std::vector<SymbolicObject>>(in))));
			}
			case ObjectCategory::List:
				return U(SymbolicObject(ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Read<std::vector<SymbolicObject>>(in)));
			case ObjectCategory::Set:
				return U(SymbolicObject(ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Read<std::set<SymbolicObject>>(in)));
			case ObjectCategory::Struct:
				return U(StructCodec(SymbolCodec(mContext), *this).Read<SymbolicObject>(in));
			case ObjectCategory::Symbol:
				return U(SymbolCodec(mContext).Read<SymbolicObject>(in));
			case ObjectCategory::Expression:
				return U(ExpressionCodec(mContext).Read<SymbolicObject>(in));
			case ObjectCategory::Type:
				return U(SymbolicObject(ExpressionCodec(mContext).Read<SymbolicType>(in)));
			case ObjectCategory::InstanceWithCanonical:
				return U(CanonicalCodec(mContext).Read<SymbolicObject>(in));
			case ObjectCategory::ReferencedTransient:
				return U(RemoteObjectCodec(mContext).Read<SymbolicObject>(in));
		}

		throw std::logic_error("Internal Unicorn Error: Non-Enum Enum Value");
	}

	inline size_t ObjectCodec::GetWriteSize(const SymbolicObject &obj) const
	{
		size_t writeSize = PrimitiveCodec<uint8_t>::GetWriteSize();

		switch (SymbolicObject(obj).GetCatagory())
		{
			case SymbolicObject::Catagory::Null:
			case SymbolicObject::Catagory::Unit:
				break;
			case SymbolicObject::Catagory::Bool:
				writeSize += PrimitiveCodec<bool>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Bool>());
				break;
			case SymbolicObject::Catagory::Int64:
				writeSize += PrimitiveCodec<int64_t>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Int64>());
				break;
			case SymbolicObject::Catagory::UInt64:
				writeSize += PrimitiveCodec<uint64_t>().GetWriteSize(obj.Get<SymbolicObject::Catagory::UInt64>());
				break;
			case SymbolicObject::Catagory::Float64:
				writeSize += PrimitiveCodec<double>().GetWriteSize(obj.Get<SymbolicObject::Catagory::Float64>());
				break;
			case SymbolicObject::Catagory::Unicode:
				writeSize += Utf8Codec().GetWriteSize(obj.Get<SymbolicObject::Catagory::Unicode>());
				break;
			case SymbolicObject::Catagory::Array:
			{
				auto &objAsArray = obj.Get<SymbolicObject::Catagory::Array>();

				writeSize += PrimitiveCodec<size_t>::GetWriteSize();
				writeSize += RuntimeLengthArrayCodec<ObjectCodec>(*this, objAsArray.size()).GetWriteSize(objAsArray);
			}
			break;
			case SymbolicObject::Catagory::List:
				writeSize += ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).GetWriteSize(obj.Get<SymbolicObject::Catagory::List>());
				break;
			case SymbolicObject::Catagory::Set:
				writeSize += ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).GetWriteSize(obj.Get<SymbolicObject::Catagory::Set>());
				break;
			case SymbolicObject::Catagory::Struct:
				writeSize += StructCodec(SymbolCodec(mContext), *this).GetWriteSize(obj.Get<SymbolicObject::Catagory::Struct>());
				break;
			case SymbolicObject::Catagory::Symbol:
				writeSize += SymbolCodec::GetWriteSize();
				break;
			case SymbolicObject::Catagory::Expression:
				writeSize += ExpressionCodec(mContext).GetWriteSize(obj.Get<SymbolicObject::Catagory::Expression>());
				break;
			case SymbolicObject::Catagory::Type:
				writeSize += ExpressionCodec(mContext).GetWriteSize(obj.Get<SymbolicObject::Catagory::Type>().GetUniqueExpression());
				break;
			case SymbolicObject::Catagory::InstanceWithCanonical:
				writeSize += CanonicalCodec(mContext).GetWriteSize(obj.Get<SymbolicObject::Catagory::InstanceWithCanonical>());
				break;
			case SymbolicObject::Catagory::ReferencedTransient:
				writeSize += RemoteObjectCodec::GetWriteSize();
				break;
		}

		return writeSize;
	}

	template <typename Out>
	inline void ObjectCodec::Write(const SymbolicObject &obj, Out &out) const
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
				PrimitiveCodec<bool>().Write(obj.Get<SymbolicObject::Catagory::Bool>(), out);
				break;
			case SymbolicObject::Catagory::Int64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Int64), out);
				PrimitiveCodec<int64_t>().Write(obj.Get<SymbolicObject::Catagory::Int64>(), out);
				break;
			case SymbolicObject::Catagory::UInt64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::UInt64), out);
				PrimitiveCodec<uint64_t>().Write(obj.Get<SymbolicObject::Catagory::UInt64>(), out);
				break;
			case SymbolicObject::Catagory::Float64:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Float64), out);
				PrimitiveCodec<double>().Write(obj.Get<SymbolicObject::Catagory::Float64>(), out);
				break;
			case SymbolicObject::Catagory::Unicode:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Unicode), out);
				Codecs::Utf8Codec().Write(obj.Get<SymbolicObject::Catagory::Unicode>(), out);
				break;
			case SymbolicObject::Catagory::Array:
			{
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Array), out);
				auto &objAsArray = obj.Get<SymbolicObject::Catagory::Array>();

				PrimitiveCodec<size_t>().Write(objAsArray.size(), out);
				RuntimeLengthArrayCodec<ObjectCodec>(*this, objAsArray.size()).Write(objAsArray, out);
			}
			break;
			case SymbolicObject::Catagory::List:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::List), out);
				ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Write(obj.Get<SymbolicObject::Catagory::List>(), out);
				break;
			case SymbolicObject::Catagory::Set:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Set), out);
				ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Write(obj.Get<SymbolicObject::Catagory::Set>(), out);
				break;
			case SymbolicObject::Catagory::Struct:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Struct), out);
				StructCodec(SymbolCodec(mContext), *this).Write(obj.Get<SymbolicObject::Catagory::Struct>(), out);
				break;
			case SymbolicObject::Catagory::Symbol:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Symbol), out);
				SymbolCodec(mContext).Write(obj.Get<SymbolicObject::Catagory::Symbol>(), out);
				break;
			case SymbolicObject::Catagory::Expression:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Expression), out);
				ExpressionCodec(mContext).Write(obj.Get<SymbolicObject::Catagory::Expression>(), out);
				break;
			case SymbolicObject::Catagory::Type:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::Type), out);
				ExpressionCodec(mContext).Write(obj.Get<SymbolicObject::Catagory::Type>().GetUniqueExpression(), out);
				break;
			case SymbolicObject::Catagory::InstanceWithCanonical:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::InstanceWithCanonical), out);
				CanonicalCodec(mContext).Write(obj.Get<SymbolicObject::Catagory::InstanceWithCanonical>(), out);
				break;
			case SymbolicObject::Catagory::ReferencedTransient:
				PrimitiveCodec<uint8_t>().Write(uint8_t(ObjectCategory::ReferencedTransient), out);
				RemoteObjectCodec(mContext).Write(obj.Get<SymbolicObject::Catagory::ReferencedTransient>(), out);
				break;
		}
	}
}
}
}
}

#endif
