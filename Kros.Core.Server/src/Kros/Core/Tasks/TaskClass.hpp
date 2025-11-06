#ifndef Kros_Core_Tasks_TaskClass_hpp
#define Kros_Core_Tasks_TaskClass_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Core/Symbolic/Class.hpp>

#include "IntentType.hpp"

namespace Kros::Core
{
	class TaskClass
	{
		public:
			explicit TaskClass(OpaqueClass value);

			operator Class() const;

			bool operator ==(const TaskClass& rhs) const;
			bool operator !=(const TaskClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			bool SubtypeOf(const ConceptClass& type);
			bool SubtypeOf(const OpaqueClass& type);
			bool SubtypeOf(const TaskClass& type);

			const IntentType& GetIntentType() const;
		private:
			Class mValue;
			IntentType mIntentType;
	};

	class ActivityClass
	{
		public:
			ActivityClass(TaskClass value);

			operator Class() const;

			bool operator ==(const ActivityClass& rhs) const;
			bool operator !=(const ActivityClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			const IntentType& GetIntentType() const;
		private:
			TaskClass mValue;
	};

	class ServiceClass
	{
		public:
			ServiceClass(TaskClass value);

			operator Class() const;

			bool operator ==(const ServiceClass& rhs) const;
			bool operator !=(const ServiceClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			const IntentType& GetIntentType() const;
		private:
			TaskClass mValue;
	};

	inline TaskClass::operator Class() const
	{
		return mValue;
	}

	inline bool TaskClass::operator ==(const TaskClass& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool TaskClass::operator !=(const TaskClass& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t TaskClass::hash_code() const
	{
		return Utils::combined_hash(mValue);
	}

	inline const IntentType& ActivityClass::GetIntentType() const
	{
		return mValue.GetIntentType();
	}

	inline const IntentType& ServiceClass::GetIntentType() const
	{
		return mValue.GetIntentType();
	}
};

namespace std
{
	template <>
	struct hash<Kros::Core::TaskClass>
	{
		inline size_t operator ()(const Kros::Core::TaskClass& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
