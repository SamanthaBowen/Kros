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

#include "EmailPanel.hpp"

#include "Kros/XrUi/Sources/PropertySource.hpp"

#include "Kros/XrUi/Widgets/Features/Label.hpp"
#include "Kros/XrUi/Widgets/Features/ProcedureButton.hpp"
#include "Kros/XrUi/Widgets/Features/TextField.hpp"
#include "Kros/XrUi/Widgets/Features/TextLineField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

EmailPanel::EmailPanel() :
	LinearContainer("Email Panel")
{
	SetAllowUserArrangement(false);
	SetSpecifiedGravity(LinearGravitySpec::Start);

	{
		auto toL = make_unique<Label>("To Label", "To");
		toL->SetAlignment(Layout::Alignment::TextStartCenter);
		AddWidget(move(toL), Layout::Alignment::TextStartBack);
	}

	{
		auto toF = make_unique<TextLineField>("To Field", "dev@example.com");
		AddWidget(move(toF));
	}

	{
		auto ccL = make_unique<Label>("Cc Label", "Cc");
		ccL->SetAlignment(Layout::Alignment::TextStartCenter);
		AddWidget(move(ccL), Layout::Alignment::TextStartBack);
	}

	auto ccF = make_shared<TextLineField>("Cc Field", "");
	AddWidget(ccF);

	auto bccL = make_shared<Label>("Bcc Label", "Bcc");
	bccL->SetAlignment(Layout::Alignment::TextStartCenter);
	AddWidget(bccL, Layout::Alignment::TextStartBack);

	auto bccF = make_shared<TextLineField>("Bcc Field", "");
	AddWidget(bccF);

	auto fromL = make_shared<Label>("From Label", "From");
	fromL->SetAlignment(Layout::Alignment::TextStartCenter);
	AddWidget(fromL, Layout::Alignment::TextStartBack);

	auto fromF = make_shared<TextLineField>("From Field", "");
	AddWidget(fromF);

	auto subjectL = make_shared<Label>("Subject Label", "Subject");
	subjectL->SetAlignment(Layout::Alignment::TextStartCenter);
	AddWidget(subjectL, Layout::Alignment::TextStartBack);

	auto subjectF = make_shared<TextLineField>("Subject Field", "Kros Demo Video");
	AddWidget(subjectF);

	auto contentL = make_shared<Label>("Content Label", "Content");
	contentL->SetAlignment(Layout::Alignment::TextStartCenter);
	AddWidget(contentL, Layout::Alignment::TextStartBack);

	{
		auto contentF = make_unique<TextField>("Content Field", "Hello viewers");
		contentF->SetSpecifiedStyle({ LayoutStyleSpec { LogicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthContainerRatio(1) } } });

		AddWidget(move(contentF));
	}

	auto sendL = make_shared<Label>("Send Label", "Send");
	auto sendButton = make_shared<ProcedureButton>("Send Button", [](){});
	sendButton->SetFaceWidget(sendL);
	sendButton->SetSpecifiedStyle(StyleTag::Accent);
	AddWidget(sendButton);

	
}
