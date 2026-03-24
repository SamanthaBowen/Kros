/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Core_Tasks_TaskClass_hpp
#define Kros_Core_Tasks_TaskClass_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Core/Symbolic/Class.hpp>

#include "IntentType.hpp"
#include "Intent.hpp"

namespace Kros::Core
{
	class Task;
	class Activity;
	class ActivityIntent;

	class TaskClass
	{
		public:
			explicit TaskClass(OpaqueClass value);

			operator Class() const;

			bool operator ==(const TaskClass& rhs) const;
			bool operator !=(const TaskClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			bool SubtypeOf(const ConceptClass& type) const;
			bool SubtypeOf(const OpaqueClass& type) const;
			bool SubtypeOf(const TaskClass& type) const;

			const IntentType& GetIntentType() const;
			std::shared_ptr<Task> Launch(Intent intent) const;
		private:
			OpaqueClass mValue;
			IntentType mIntentType;
	};

	class ActivityClass
	{
		public:
			explicit ActivityClass(TaskClass value);

			operator Class() const;

			bool operator ==(const ActivityClass& rhs) const;
			bool operator !=(const ActivityClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ActivityIntentType GetIntentType() const;
			std::shared_ptr<Activity> Launch(ActivityIntent intent) const;
		private:
			TaskClass mValue;
	};

	class ServiceClass
	{
		public:
			explicit ServiceClass(TaskClass value);

			operator Class() const;

			bool operator ==(const ServiceClass& rhs) const;
			bool operator !=(const ServiceClass& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ServiceIntentType GetIntentType() const;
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

	inline ActivityIntentType ActivityClass::GetIntentType() const
	{
		return ActivityIntentType(mValue.GetIntentType());
	}

	inline ServiceIntentType ServiceClass::GetIntentType() const
	{
		return ServiceIntentType(mValue.GetIntentType());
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

#include "Task.hpp"

#endif
