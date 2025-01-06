#ifndef Kros_Core_Symbolic_DataClass_hpp
#define Kros_Core_Symbolic_DataClass_hpp

#include <memory>

#include "DataClassInfo.hpp"

namespace Kros::Core
{
	class Context;
	class Object;
	class FiatDataClass;

	namespace detail
	{
		struct ObjectData;
		struct ObjectDataView;
		class ObjectEncodingType;
		struct DataClassImpl;
	}

	class DataClass
	{
		friend Context;
		friend detail::DataClassImpl;
		friend detail::ObjectData;
		friend detail::ObjectDataView;
		friend detail::ObjectEncodingType;

		public:
			static FiatDataClass GetSymbolicType();

			explicit DataClass(const Object& other);
			~DataClass();

			operator Object() const;
			explicit operator FiatDataClass() const;

			bool operator ==(const DataClass& rhs) const;
			bool operator !=(const DataClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const DataClass& rhs) const;

			bool IsFiatDataClass() const;
			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const DataClass& type) const;

			const DataClassInfo& GetInfo() const;
		private:
			std::shared_ptr<const detail::DataClassImpl> mImpl;

			DataClass(std::shared_ptr<const detail::DataClassImpl> impl);
	};

	inline DataClass::DataClass(std::shared_ptr<const detail::DataClassImpl> impl) :
		mImpl(std::move(impl))
	{
	}

	inline bool DataClass::operator ==(const DataClass& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool DataClass::operator !=(const DataClass& rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t DataClass::hash_code() const
	{
		return std::hash<std::shared_ptr<const detail::DataClassImpl>>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::DataClass>
	{
		inline size_t operator ()(const Kros::Core::DataClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "FiatDataClass.hpp"

#endif
