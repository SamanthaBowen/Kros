#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Base_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Base_hpp

#include "../ObjectDataView.hpp"
#include "../ObjectData.hpp"

#include "../Serializers/Base.hpp"

namespace Kros::Core::detail
{
	template <typename T, typename Enabled = void>
	struct SymbolicTraits;

	template <typename T, ObjectPrimitiveType Type>
	struct SymbolicTraitsPrimitiveImpl
	{
		inline static bool Is(ObjectDataView data)
		{
			return data.Type == Type;
		}

		inline static T FromData(ObjectDataView data)
		{
			if (data.Type == Type)
			{
				auto canonicalEncoded = data.CanonicalEncoded;
				return Serializer<T>::Read(canonicalEncoded, data.Meta);
			}
			else
				throw std::bad_cast();
		}

		inline static ObjectData ToData(const T& obj)
		{
			ObjectData data { Type };

			Serializer<T>::Write(data.CanonicalEncoded, &data.Meta, obj);
			return data;
		}
	};

	template <typename T, typename Impl>
	struct SymbolicTraitsOpaqueImpl
	{
		inline static bool Is(ObjectDataView data)
		{
			return SymbolicTraits<std::shared_ptr<Impl>>::Is(data);
		}

		inline static T FromData(ObjectDataView data)
		{
			return SymbolicTraits<std::shared_ptr<Impl>>::FromData(data);
		}

		inline static ObjectData ToData(const T& obj)
		{
			return SymbolicTraits<std::shared_ptr<Impl>>::ToData(obj);
		}
	};
}

#endif
