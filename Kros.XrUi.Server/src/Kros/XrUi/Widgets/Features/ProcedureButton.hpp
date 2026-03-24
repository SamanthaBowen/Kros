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

#ifndef Kros_XrUi_Widgets_Features_ProcedureButton_hpp
#define Kros_XrUi_Widgets_Features_ProcedureButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Kros/XrUi/Sources/StorageSource.hpp"
#include "Kros/XrUi/Widgets/ButtonBase.hpp"

namespace Kros::XrUi::Widgets::Features
{
	// TODO: Disable when Source can not be read.
	//! \brief A button that invokes a binded procedure when pressed.
	class ProcedureButton :
		public WrapperFeature<std::function<void ()>, ButtonBase>
	{
		public:
			ProcedureButton();
			ProcedureButton(std::function<void ()> value);
			ProcedureButton(std::shared_ptr<Sources::Source<std::function<void ()>>> source);
			ProcedureButton(const Utils::Text::utf8 &name);
			ProcedureButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<std::function<void ()>>> source);
			ProcedureButton(Utils::Text::utf8 name, std::function<void ()> value);

			template <typename U>
			ProcedureButton(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				ProcedureButton(name, std::make_shared<Sources::AdapterSource<std::function<void ()>>>(source))
			{
			}

			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::shared_ptr<Sources::Source<std::function<void ()>>> source,
				std::shared_ptr<Widget> faceWidget
			);

			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::shared_ptr<Sources::Source<std::function<void ()>>> source,
				std::unique_ptr<Widget> faceWidget
			);

			template <typename W>
			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::shared_ptr<Sources::Source<std::function<void ()>>> source,
				std::shared_ptr<W> faceWidget
			);

			template <typename W>
			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::shared_ptr<Sources::Source<std::function<void ()>>> source,
				std::unique_ptr<W> faceWidget
			);

			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::function<void ()> value,
				std::unique_ptr<Widget> faceWidget
			);

			template <typename W>
			ProcedureButton
			(
				Utils::Text::utf8 name,
				std::function<void ()> value,
				std::unique_ptr<W> faceWidget
			);

			virtual ~ProcedureButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);
		private:
			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;
	};

	template <typename W>
	inline ProcedureButton::ProcedureButton
	(
		Utils::Text::utf8 name,
		std::shared_ptr<Sources::Source<std::function<void ()>>> source,
		std::shared_ptr<W> faceWidget
	) :
		ProcedureButton(std::move(name), std::move(source), std::shared_ptr<Widget>(std::move(faceWidget)))
	{
	}

	template <typename W>
	inline ProcedureButton::ProcedureButton
	(
		Utils::Text::utf8 name,
		std::shared_ptr<Sources::Source<std::function<void ()>>> source,
		std::unique_ptr<W> faceWidget
	) :
		ProcedureButton(std::move(name), std::move(source), std::unique_ptr<Widget>(std::move(faceWidget)))
	{
	}

	template <typename W>
	inline ProcedureButton::ProcedureButton
	(
		Utils::Text::utf8 name,
		std::function<void ()> value,
		std::unique_ptr<W> faceWidget
	) :
		ProcedureButton(std::move(name), std::move(value), std::unique_ptr<Widget>(std::move(faceWidget)))
	{
	}
}

#endif
