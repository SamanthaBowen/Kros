#include "BookPanel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Reference/Papers.hpp"
#include "Unicorn/Xr/Widgets/Containers/BookContainer.hpp"
#include "Unicorn/Xr/Widgets/Features/RangeSlider.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

namespace
{
	std::shared_ptr<TextField> CreatePaper()
	{
		auto paper = yield_shared(new TextField());

		paper->SetValue
		(
			"A Paper on the Inner Meaning of A Pointer" "\n"
			"Pointer ID: (" + std::to_string(uint64_t(paper.get()) % 10) + ") " + std::to_string(uint64_t(paper.get())) + "\n"
			"\n"
			"It is known that the pointer by the name listed at the top " "\n"
			"of the paper addresses this text field, but what may not be " "\n"
			"known is that it is contained as a reference-counted " "\n"
			"\"shared pointer\" implemented by a standard library." "\n"
			"\n"
			"That was just an abstract, because:" "\n"
			"Lorem ipsum dolor sit amet consectetur adipiscing elit, " "\n"
			"tortor justo curabitur interdum malesuada odio pulvinar " "\n"
			"proin, diam habitant felis aptent rhoncus parturient. " "\n"
			"Absolumtum equine kuso de specificus pony. " "\n"
			"Parturient interdum rhoncus sit amet consectetur adipiscing " "\n"
			"ipsum malesuada odio pulvinar proin, diam habitant felis. " "\n"
		);

		paper->SetSize
		(
			Papers::IsoA4::Width,
			Papers::IsoA4::Height,
			1*cm
		);

		return paper;
	}
}

BookPanel::BookPanel() :
	LinearPanel("Book Panel")
{
	SetAllowUserArrangement(false);

	auto bookContainer = yield_shared(new BookContainer());
	AddWidget(bookContainer);
	bookContainer->SetAllowUserArrangement(true);

	for (auto i = 0; i < 8; ++i)
		bookContainer->AddWidget(CreatePaper());

	bookContainer->SetTopPagesCount(2);
	bookContainer->SetFirstTopPageIndex(2);

	auto scrollS =
		make_shared<PropertySource<pair<double, double>>>
		(
			[bookContainer]()
			{
				const auto range = bookContainer->GetTopPagesRange();

				return pair<double, double>{ range.first, range.second };
			},
			[bookContainer](auto &&val)
			{
				bookContainer->SetTopPagesRange(round(val.first), round(val.second));
			},
			[bookContainer](auto &&handler)
			{
				return
					bookContainer->AddTopPagesRangeChangedHandler
					(
						[handler {std::move(handler)}](auto &&o, auto &&n)
						{
							handler({o.first, o.second}, {n.first, n.second});
						}
					);
			}
		);

	auto scrollBar = yield_shared(new RangeSlider("Scroll Bar", scrollS, ContentDirection::Next));
	scrollBar->SetMinimum(0);
	scrollBar->SetMaximum(size(bookContainer->GetWidgets()));
	AddWidget(scrollBar);
}
