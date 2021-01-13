#ifndef Unicorn_Xr_Widgets_Features_ProcedureButton_hpp
#define Unicorn_Xr_Widgets_Features_ProcedureButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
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
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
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
