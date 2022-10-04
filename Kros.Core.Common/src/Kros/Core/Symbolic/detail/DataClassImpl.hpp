#ifndef Kros_Core_Symbolic_detail_DataClassImpl_hpp
#define Kros_Core_Symbolic_detail_DataClassImpl_hpp

#include <unordered_set>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataView;

	struct DataClassImpl :
		std::enable_shared_from_this<DataClassImpl>
	{
		Object Key;
		std::unordered_set<Symbol> CanonicalFields;
		std::string String;

		DataClassImpl(Object key);

		Symbol GetCanonicalField() const;
		ObjectData ReadObjectData(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra) const;
		void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, ObjectDataView obj) const;
	};
}

#endif
