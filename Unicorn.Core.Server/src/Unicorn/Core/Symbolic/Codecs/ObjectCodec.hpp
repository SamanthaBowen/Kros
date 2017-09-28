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
	U ObjectCodec::Read(In &in) const
	{
		auto category = PrimitiveCodec<uint8_t>().Read<ObjectCategory>(in);

		// TODO: Use SymbolicObject.

		switch (category)
		{
			case ObjectCategory::Null:
				return U(nullptr);
			case ObjectCategory::Unit:
				return U(std::monostate());
			case ObjectCategory::Bool:
				return PrimitiveCodec<bool>().Read<U>(in);
			case ObjectCategory::Int64:
				return PrimitiveCodec<int64_t>().Read<U>(in);
			case ObjectCategory::UInt64:
				return PrimitiveCodec<uint64_t>().Read<U>(in);
			case ObjectCategory::Float64:
				return PrimitiveCodec<double>().Read<U>(in);
			case ObjectCategory::Unicode:
				return Utf8Codec<PrimitiveCodec<size_t>>().Read<U>(in);
			case ObjectCategory::Array:
			{
				size_t length = PrimitiveCodec<size_t>().Read<size_t>(in);
				return RuntimeLengthArrayCodec<ObjectCodec>(*this, length).Read<U>(in);
			}
			case ObjectCategory::List:
				return ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Read<U>(in);
			case ObjectCategory::Set:
				return ListCodec<ObjectCodec, PrimitiveCodec<size_t>>(*this).Read<U>(in);
			case ObjectCategory::Struct:
				return StructCodec(SymbolCodec(mContext), *this).Read<U>(in);
			case ObjectCategory::Symbol:
				return SymbolCodec(mContext).Read<U>(in);
			case ObjectCategory::Expression:
				return ExpressionCodec(mContext).Read<U>(in);
			case ObjectCategory::Type:
				return U(ExpressionCodec(mContext).Read<SymbolicType>(in));
			case ObjectCategory::InstanceWithCanonical:
				return U(CanonicalCodec(mContext).Read<SymbolicCanonical>(in));
			case ObjectCategory::ReferencedTransient:
				return RemoteObjectCodec(mContext).Read<U>(in);
		}
	}

	size_t ObjectCodec::GetWriteSize(const SymbolicObject &obj) const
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
	void ObjectCodec::Write(const SymbolicObject &obj, Out &out) const
	{
		// TODO: Finish
	}
}
}
}
}

#endif
