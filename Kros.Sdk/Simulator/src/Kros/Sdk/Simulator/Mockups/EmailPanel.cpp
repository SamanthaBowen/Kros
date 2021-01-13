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
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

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

	auto subjectF = make_shared<TextLineField>("Subject Field", "Unicorn Demo Video");
	AddWidget(subjectF);

	auto contentL = make_shared<Label>("Content Label", "Content");
	contentL->SetAlignment(Layout::Alignment::TextStartCenter);
	AddWidget(contentL, Layout::Alignment::TextStartBack);

	auto contentF = make_shared<TextField>("Content Field", "Hello viewers");
	AddWidget(contentF, LinearContainer::AlongSizeMode::Max);

	auto sendL = make_shared<Label>("Send Label", "Send");
	auto sendButton = make_shared<ProcedureButton>("Send Button", [](){});
	sendButton->SetFaceWidget(sendL);
	sendButton->SetSpecifiedStyle(StyleTag::Accent);
	AddWidget(sendButton);
}
