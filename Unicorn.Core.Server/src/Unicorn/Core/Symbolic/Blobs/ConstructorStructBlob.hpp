#ifndef Unicorn_Core_Symbolic_Blobs_ConstructorStructBlob_hpp
#define Unicorn_Core_Symbolic_Blobs_ConstructorStructBlob_hpp

#include "TupleBlob.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Blobs
{
	namespace detail
	{
		template <typename T, size_t... Indexes, typename... Elements>
		T MakeFromTuple(const std::tuple<Elements...> &tuple)
		{
			return T(std::get<Indexes>(tuple)...);
		}
	}

	template <typename Container, typename Element, Element Container::*Member, size_t ConstructorParamIndex, typename ElementBlob>
	struct ConstructorStructMember
	{
		using Container_ = Container;
		using Element_ = Element;
		static constexpr Element Container::*Member_ = Member;
		static constexpr size_t Index_ = ConstructorParamIndex;
		using ElementBlob_ = ElementBlob;
	};

	template <typename Struct, typename... StructMembers>
	class ConstructorStructBlob
	{
		public:
			template <typename Object>
			Object Read(char *&data)
			{
				return
					Object
					(
						detail::MakeFromTuple<Struct, StructMembers::Index_...>
						(
							TupleBlob<typename StructMembers::ElementBlob_...>()
								.template Read<std::tuple<typename StructMembers::Element_...>>(data)
						)
					);
			}

			template <typename Object>
			size_t GetWriteSize(const Object &obj)
			{
				return
					TupleBlob<typename StructMembers::ElementBlob_...>().GetWriteSize
					(
						std::make_tuple(obj.*StructMembers::Member_...)
					);
			}

			template <typename Object, typename Out>
			void Write(const Object &obj, Out &out)
			{
				return
					TupleBlob<typename StructMembers::ElementBlob_...>().Write
					(
						std::make_tuple(obj.*StructMembers::Member_...),
						out
					);
			}
	};
}
}
}
}

#endif
