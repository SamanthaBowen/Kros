#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Base_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Base_hpp

#include <type_traits>

namespace Kros::Core
{
	// Exposition
	/*
	template <typename T>
	struct SymbolicTraits
	{
		static Type GetType();

		// For Custom Data Classes
		static Object GetCanonicalFieldValue(const T& obj, Symbol field);
		static T InstanceFromCanonical(Symbol field, Object value);

		// For Generated Custom Data Classes
		static DataClassInfo GetInfo();
		static std::vector<Symbol> GetCanonicalFields();

		// For Custom Opaque Classes
		static std::shared_ptr<Opaque> GetOpaque(T obj);
		static T InstanceFromOpaque(std::shared_ptr<decltype(GetOpaque(std::declval<T>()))> opaque);

		// For Alterantive Object Representations
		static U GetObjectCastableValue(const T& val);
		static T GetFromObjectCastableValue(const U& val);
	}
	*/

	template <typename T, typename Enabled = void>
	struct SymbolicTraits;

	template <typename T, typename Enabled = void>
	struct HasSymbolicTraits : std::false_type
	{
	};

	template <typename T>
	struct HasSymbolicTraits<T, std::void_t<decltype(SymbolicTraits<T>::GetType())>> : std::true_type
	{
	};

	template <typename T>
	inline const bool HasSymbolicTraits_v = HasSymbolicTraits<T>::value;
}

#endif
