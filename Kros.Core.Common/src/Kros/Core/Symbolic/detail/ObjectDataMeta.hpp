#ifndef Kros_Core_Symbolic_detail_ObjectDataMeta_hpp
#define Kros_Core_Symbolic_detail_ObjectDataMeta_hpp

#include <memory>
#include <optional>
#include <vector>

#include <Kros/Core/Symbolic/OpaqueId.hpp>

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
			std::optional<OpaqueAccess> TryGetOpaqueAccess(OpaqueId id) const;
			std::optional<OpaqueStub> TryGetOpaqueStub(OpaqueId id) const;

			void Add(OpaqueAccess access);
			void Add(OpaqueStub stub);

			std::vector<OpaqueAccess> MoveOpaqueAccesses();
			std::vector<OpaqueStub> MoveOpaqueStubs();
		private:
			std::vector<OpaqueAccess> mOpaqueAccesses;
			std::vector<OpaqueStub> mOpaqueStubs;
	};

	inline std::vector<OpaqueAccess> ObjectDataMeta::MoveOpaqueAccesses()
	{
		return std::move(mOpaqueAccesses);
	}

	inline std::vector<OpaqueStub> ObjectDataMeta::MoveOpaqueStubs()
	{
		return std::move(mOpaqueStubs);
	}
}

#include <Kros/Core/Symbolic/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/OpaqueStub.hpp>

#endif
