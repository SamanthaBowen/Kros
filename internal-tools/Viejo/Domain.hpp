/*
	Viejo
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

#ifndef Viejo_Domain_hpp
#define Viejo_Domain_hpp

#include <string>
#include <string_view>
#include <mono/metadata/appdomain.h>
#include <mono/jit/jit.h>

namespace Mono
{
	struct ArrayBound;
	
	class Assembly;
	class Class;
	class UnhandledObject;
	class UnhandledArray;
	class UnhandledString;
	class UnhandledValueObject;
	
	namespace detail
	{
		template <typename T>
		struct TypeTraits;
	}
	
	class Domain
	{
		public:
			static Domain GetCurrent();
			
			Domain(const Domain &other) = delete;
			
			Domain(MonoDomain* internal);
			explicit Domain(std::string name);
			
			~Domain();
			
			operator MonoDomain*() const;
			
			constexpr MonoDomain* GetInternal() const;
			
			// TODO: Take std::filesystem::path
			Assembly OpenAssembly(std::string filepath);
			
			template <typename T>
			std::enable_if_t<detail::TypeTraits<T>::IsValueType, UnhandledObject> Box(T value);
			
			UnhandledObject Box(const UnhandledValueObject &value);
			
			template <typename... Lengths>
			UnhandledArray NewArray(Class elementClass, Lengths... lengths);
			
			template <typename... Bounds>
			UnhandledArray NewArrayWithArrayClass(Class arrayClass, Bounds... bounds);
			
			UnhandledArray NewArrayWithArrayClass(Class arrayClass, const std::vector<ArrayBound> &bounds);
			
			UnhandledString NewString(const std::string_view &text);
			UnhandledString NewString(const std::u16string_view &text);
			
			int ExecuteMain(Assembly &assembly, int argc, char** argv);
		private:
			MonoDomain* mInternal;
			bool mOwns;
			// TODO: enum { Jit, Interpreter } mRuntimeMode;
	};
}

#include "Assembly.hpp"
#include "Class.hpp"
#include "UnhandledObject.hpp"
#include "UnhandledString.hpp"
#include "UnhandledArray.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	Domain Domain::GetCurrent()
	{
		return mono_domain_get();
	}
	
	inline Domain::Domain(std::string name) :
		mInternal(mono_jit_init(name.c_str())),
		mOwns(true)
	{
	}
	
	inline Domain::Domain(MonoDomain* internal) :
		mInternal(internal),
		mOwns(false)
	{
	}
	
	inline Domain::~Domain()
	{
		if (mOwns and mInternal)
			mono_jit_cleanup(mInternal);
	}
	
	inline Domain::operator MonoDomain*() const
	{
		return GetInternal();
	}
	
	inline constexpr MonoDomain* Domain::GetInternal() const
	{
		return mInternal;
	}
	
	inline Assembly Domain::OpenAssembly(std::string filepath)
	{
		auto assembly = mono_domain_assembly_open(mInternal, filepath.c_str());
		
		if (assembly)
			return assembly;
		else
			throw std::runtime_error("Failed to open assembly.");
	}
	
	template <typename T>
	std::enable_if_t<detail::TypeTraits<T>::IsValueType, UnhandledObject> Domain::Box(T value)
	{
		return UnhandledObject(mono_value_box(mInternal, detail::TypeTraits<T>::GetClass().GetInternal(), &value));
	}
	
	inline UnhandledObject Domain::Box(const UnhandledValueObject &value)
	{
		return mono_value_box(mInternal, value.GetClass().GetInternal(), const_cast<void*>(value.GetData()));
	}
	
	template <typename... Lengths>
	inline UnhandledArray Domain::NewArray(Class elementClass, Lengths... lengths)
	{
		return
			NewArrayWithArrayClass
			(
				GetArrayClass(elementClass, sizeof...(Lengths)),
				lengths...
			);
	}
	
	template <typename... Bounds>
	UnhandledArray Domain::NewArrayWithArrayClass(Class arrayClass, Bounds... bounds)
	{
		return
			NewArrayWithArrayClass
			(
				arrayClass,
				std::vector<ArrayBound> { ArrayBound(bounds)... }
			);
	}
	
	inline UnhandledArray Domain::NewArrayWithArrayClass(Class arrayClass, const std::vector<ArrayBound> &bounds)
	{
		if (arrayClass.GetRank() != bounds.size())
			throw std::invalid_argument("Rank mismatch.");
		
		std::vector<uintptr_t> lengths;
		std::vector<intptr_t> lowerBounds;
		
		lengths.reserve(bounds.size());
		lowerBounds.reserve(bounds.size());
		
		for (size_t i = 0; i < bounds.size(); ++i)
		{
			lengths.push_back(bounds[i].Length);
			lowerBounds.push_back(bounds[i].LowerBound);
		}
		
		return mono_array_new_full(mInternal, arrayClass, lengths.data(), lowerBounds.data());
	}
	
	inline UnhandledString Domain::NewString(const std::string_view &text)
	{
		return mono_string_new_len(mInternal, text.data(), text.size());
	}
	
	inline UnhandledString Domain::NewString(const std::u16string_view &text)
	{
		return mono_string_new_utf16(mInternal, (const uint16_t *)(text.data()), text.size());
	}
	
	inline int Domain::ExecuteMain(Assembly &assembly, int argc, char** argv)
	{
		return mono_jit_exec(mInternal, assembly.GetInternal(), argc, argv);
	}
}

#endif
