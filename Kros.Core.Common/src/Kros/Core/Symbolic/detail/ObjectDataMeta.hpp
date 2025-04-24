#ifndef Kros_Core_Symbolic_detail_ObjectDataMeta_hpp
#define Kros_Core_Symbolic_detail_ObjectDataMeta_hpp

#include <memory>
#include <optional>
#include <vector>

#include <Kros/Core/Symbolic/Opaques/OpaqueId.hpp>

namespace Kros::Core
{
	class OpaqueAccess;
	class OpaqueStub;
}

namespace Kros::Core::detail
{
	class ObjectDataMeta
	{
		public:
			ObjectDataMeta();
			ObjectDataMeta(const ObjectDataMeta& other);
			ObjectDataMeta(ObjectDataMeta&& other);
			~ObjectDataMeta();

			ObjectDataMeta& operator =(const ObjectDataMeta& other);
			ObjectDataMeta& operator =(ObjectDataMeta&& other);

			std::optional<OpaqueAccess> TryGetOpaqueAccess(OpaqueId id) const;
			std::optional<OpaqueStub> TryGetOpaqueStub(OpaqueId id) const;

			void Add(OpaqueAccess access);
			void Add(OpaqueStub stub);
			void Add(const ObjectDataMeta& meta);

			std::vector<OpaqueAccess> MoveOpaqueAccesses();
			std::vector<OpaqueStub> MoveOpaqueStubs();
		private:
			std::vector<OpaqueAccess> mOpaqueAccesses;
			std::vector<OpaqueStub> mOpaqueStubs;
	};
}

#endif
