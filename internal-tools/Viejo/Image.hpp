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

#ifndef Viejo_Image_hpp
#define Viejo_Image_hpp

#include <optional>
#include <string>
#include <mono/metadata/image.h>

namespace Mono
{
	class Class;
	
	class Image
	{
		public:
			Image(const Image &other) = delete;
			Image(Image &&other);
			
			Image(MonoImage* internal);
			
			~Image();
			
			MonoImage* GetInternal();
			std::optional<Class> TryGetClass(std::string namespace_, std::string name);
			Class GetClass(std::string namespace_, std::string name);
		private:
			MonoImage* mInternal;
	};
	
	Image GetCorlib();
}

#include "Class.hpp"

namespace Mono
{
	inline Image::Image(Image &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline Image::Image(MonoImage* internal) :
		mInternal(internal)
	{
	}
	
	inline Image::~Image()
	{
	}
	
	inline MonoImage* Image::GetInternal()
	{
		return mInternal;
	}
	
	inline std::optional<Class> Image::TryGetClass(std::string namespace_, std::string name)
	{
		if (auto class_ = mono_class_from_name(mInternal, namespace_.c_str(), name.c_str()))
			return class_;
		else
			return std::nullopt;
	}
	
	inline Class Image::GetClass(std::string namespace_, std::string name)
	{
		if (auto class_ = TryGetClass(std::move(namespace_), std::move(name)))
			return std::move(*class_);
		else
			throw std::logic_error("Class not found.");
	}
	
	inline Image GetCorlib()
	{
		return mono_get_corlib();
	}
}

#endif
