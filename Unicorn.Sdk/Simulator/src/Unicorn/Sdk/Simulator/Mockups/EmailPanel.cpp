#include "EmailPanel.hpp"

#include "Unicorn/Xr/Sources/PropertySource.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

EmailPanel::EmailPanel() :
	LinearContainer("Email Panel")
{
	SetAllowUserArrangement(false);
	SetGravity(Layout::LinearAlignment::Start);

	{
		auto toL = make_unique<Label>("To Label", "To");
		toL->SetAlignment(Layout::Alignment::TextStart);
		AddWidget(move(toL), Layout::Alignment::TextStart);
	}

	{
		auto toF = make_unique<TextLineField>("To Field", "dev@example.com");
		AddWidget(move(toF));
	}

	{
		auto ccL = make_unique<Label>("Cc Label", "Cc");
		ccL->SetAlignment(Layout::Alignment::TextStart);
		AddWidget(move(ccL), Layout::Alignment::TextStart);
	}

	auto ccF = make_shared<TextLineField>("Cc Field", "");
	AddWidget(ccF);

	auto bccL = make_shared<Label>("Bcc Label", "Bcc");
	bccL->SetAlignment(Layout::Alignment::TextStart);
	AddWidget(bccL, Layout::Alignment::TextStart);

	auto bccF = make_shared<TextLineField>("Bcc Field", "");
	AddWidget(bccF);

	auto fromL = make_shared<Label>("From Label", "From");
	fromL->SetAlignment(Layout::Alignment::TextStart);
	AddWidget(fromL, Layout::Alignment::TextStart);

	auto fromF = make_shared<TextLineField>("From Field", "");
	AddWidget(fromF);

	auto subjectL = make_shared<Label>("Subject Label", "Subject");
	subjectL->SetAlignment(Layout::Alignment::TextStart);
	AddWidget(subjectL, Layout::Alignment::TextStart);

	auto subjectF = make_shared<TextLineField>("Subject Field", "Unicorn Media Published!");
	AddWidget(subjectF);

	auto contentL = make_shared<Label>("Content Label", "Content");
	contentL->SetAlignment(Layout::Alignment::TextStart);
	AddWidget(contentL, Layout::Alignment::TextStart);

	auto contentF = make_shared<TextField>("Content Field", "");
	AddWidget(contentF, LinearContainer::AlongSizeMode::Max);

	auto sendL = make_shared<Label>("Send Label", "Send");
	auto sendButton = make_shared<ProcedureButton>("Send Button", [](){});
	sendButton->SetFaceWidget(sendL);
	AddWidget(sendButton);
}
