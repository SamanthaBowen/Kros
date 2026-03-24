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

#ifndef Kros_XrUi_Scenes_Shaders_ShaderArg_hpp
#define Kros_XrUi_Scenes_Shaders_ShaderArg_hpp

#include <variant>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

#include <Kros/Utils/Hash/hasher.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "Kros/XrUi/Scenes/Elements/Element.hpp"
#include "Kros/XrUi/Scenes/TextureUnitView.hpp"

namespace Kros::XrUi::Scenes
{
	class ShaderArg;

	template <typename T>
	const T* get_if(const ShaderArg* obj);

	template <typename T>
	T* get_if(ShaderArg* obj);

	class ShaderArg
	{
		template <typename T>
		friend const T* Scenes::get_if(const ShaderArg* obj);

		template <typename T>
		friend T* Scenes::get_if(ShaderArg* obj);

		public:
			ShaderArg(float value);
			ShaderArg(boost::qvm::vec<float, 2> value);
			ShaderArg(boost::qvm::vec<float, 3> value);
			ShaderArg(boost::qvm::vec<float, 4> value);
			ShaderArg(boost::qvm::mat<float, 3, 3> value);
			ShaderArg(boost::qvm::mat<float, 4, 4> value);
			ShaderArg(Aux::Graphics::Colors::Colora value);
			ShaderArg(std::shared_ptr<TextureUnitView> value);

			bool operator ==(const ShaderArg& rhs) const;
			bool operator !=(const ShaderArg& rhs) const;
		private:
			std::variant
			<
				float,
				boost::qvm::vec<float, 2>,
				boost::qvm::vec<float, 3>,
				boost::qvm::vec<float, 4>,
				boost::qvm::mat<float, 3, 3>,
				boost::qvm::mat<float, 4, 4>,
				Aux::Graphics::Colors::Colora,
				std::shared_ptr<TextureUnitView>
			>
			mValue;
	};

	template <typename T>
	const T& get(const ShaderArg& obj);

	template <typename T>
	T& get(ShaderArg& obj);

	inline ShaderArg::ShaderArg(float value) : mValue(value) {}
	inline ShaderArg::ShaderArg(boost::qvm::vec<float, 2> value) : mValue(value) {}
	inline ShaderArg::ShaderArg(boost::qvm::vec<float, 3> value) : mValue(value) {}
	inline ShaderArg::ShaderArg(boost::qvm::vec<float, 4> value) : mValue(value) {}
	inline ShaderArg::ShaderArg(boost::qvm::mat<float, 3, 3> value) : mValue(value) {}
	inline ShaderArg::ShaderArg(boost::qvm::mat<float, 4, 4> value) : mValue(value) {}
	inline ShaderArg::ShaderArg(Aux::Graphics::Colors::Colora value) : mValue(value) {}
	inline ShaderArg::ShaderArg(std::shared_ptr<TextureUnitView> value) : mValue(std::move(value)) {}

	inline bool ShaderArg::operator ==(const ShaderArg& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ShaderArg::operator !=(const ShaderArg& rhs) const
	{
		return mValue != rhs.mValue;
	}

	template <typename T>
	inline const T* get_if(const ShaderArg* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	inline T* get_if(ShaderArg* obj)
	{
		return get_if<T>(&obj->mValue);
	}

	template <typename T>
	inline const T& get(const ShaderArg& obj)
	{
		if (const auto ptr = get_if<T>(&obj))
			return *ptr;
		else
			throw std::bad_cast();
	}

	template <typename T>
	inline T& get(ShaderArg& obj)
	{
		if (const auto ptr = get_if<T>(&obj))
			return *ptr;
		else
			throw std::bad_cast();
	}
}

#endif
