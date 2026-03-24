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

#include "BookPanel.hpp"

#include "Kros/XrUi/Sources/PropertySource.hpp"
#include "Kros/XrUi/Reference/Papers.hpp"
#include "Kros/XrUi/Widgets/Containers/BookContainer.hpp"
#include "Kros/XrUi/Widgets/Features/RangeSlider.hpp"
#include "Kros/XrUi/Widgets/Features/TextField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

namespace
{
	std::shared_ptr<TextField> CreatePaper()
	{
		auto paper = make_shared<TextField>();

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

		paper->SetSpecifiedSize
		(
			Papers::IsoA4::Width,
			Papers::IsoA4::Height,
			1*cm
		);

		return paper;
	}
}

BookPanel::BookPanel() :
	LinearContainer("Book Panel")
{
	SetAllowUserArrangement(false);

	auto bookContainer = make_shared<BookContainer>();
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

	auto scrollBar = make_unique<RangeSlider>("Scroll Bar", scrollS, DirectionSpec::Next);
	scrollBar->SetMinimum(0);
	scrollBar->SetMaximum(size(bookContainer->GetWidgets()));
	AddWidget(move(scrollBar));
}
