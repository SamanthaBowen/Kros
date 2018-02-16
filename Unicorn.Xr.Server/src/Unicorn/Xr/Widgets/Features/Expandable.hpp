#ifndef Unicorn_Xr_Widgets_Features_Expandable_hpp
#define Unicorn_Xr_Widgets_Features_Expandable_hpp

#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

#include "Feature.hpp"
#include "ToggleButton.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
	/*!
		\brief A feature that shows a small preview of a value, but can be expanded.
	*/
	template <typename T>
	class Expandable :
		public Feature<T>
	{
		public:
			using WidgetFactory = std::shared_ptr<Widget>(std::shared_ptr<Sources::Source<T>>);

			Expandable
			(
				const Utils::Text::utf8 &name,
				std::function<WidgetFactory> previewFactory,
				std::function<WidgetFactory> expandedFactory
			);

			virtual ~Expandable() = default;
		protected:
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
		private:
			Sources::WrapperSource<bool> mExpandedSource;

			std::shared_ptr<Containers::LinearPanel> mPanel;
			std::shared_ptr<ToggleButton> mExpandButton;
			std::shared_ptr<Widget> mExpanded;
			std::function<WidgetFactory> mPreviewFactory;
			std::function<WidgetFactory> mExpandedFactory;

			void HandleExpandedChanged(bool oldValue, bool newValue);
	};

	template <typename T>
	Expandable<T>::Expandable
	(
		const Utils::Text::utf8 &name,
		std::function<WidgetFactory> previewFactory,
		std::function<WidgetFactory> expandedFactory
	) :
		Feature<T>(name),
		mExpandedSource(false),
		mPanel(Feature<T>::AddChild(yield_shared(new Containers::LinearPanel()))),
		mExpandButton
		(
			mPanel->AddWidget
			(
				yield_shared
				(
					new ToggleButton
					(
						"Expand/Collapse Toggle",
						std::shared_ptr<Sources::Source<bool>>(&mExpandedSource, [](auto &&){})
					)
				)
			)
		),
		mExpanded(nullptr),
		mPreviewFactory(std::move(previewFactory)),
		mExpandedFactory(std::move(expandedFactory))
	{
		mExpandedSource.AddValueChangedHandler
		(
			[this](const std::optional<bool> &o, const std::optional<bool> &n)
			{ HandleExpandedChanged(*o, *n); }
		);

		mPanel->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetMinimumSize(n); });
		mPanel->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetPreferredSize(n); });
		mPanel->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { Feature<T>::SetMaximumSize(n); });

		mExpandButton->SetFaceWidget
		(
			mPreviewFactory
			(
				std::shared_ptr<Sources::Source<T>>(Feature<T>::GetWrapperSource(), [](auto &&){})
			)
		);
	}

	template <typename T>
	void Expandable<T>::HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize)
	{
		mPanel->SetSize(newSize);
	}

	template <typename T>
	void Expandable<T>::HandleExpandedChanged(bool oldValue, bool newValue)
	{
		if (!oldValue && newValue)
		{
			mExpanded =
				mExpandedFactory
				(
					std::shared_ptr<Sources::Source<T>>(Feature<T>::GetWrapperSource(), [](auto &&){})
				);

			mPanel->AddWidget(mExpanded, true);
		}
		else if (oldValue && !newValue)
		{
			mPanel->RemoveWidget(mExpanded);
			mExpanded = nullptr;
		}
	}
}
}
}
}

#endif
