#include "EmailPanel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"

#include "Unicorn/Xr/Widgets/Features/Sources/PropertySource.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;
using namespace Unicorn::Xr::Tests;

EmailPanel::EmailPanel() :
	LinearPanel("Email Panel")
{
	SetAllowUserArrangement(false);
	SetGravity(ContentLinearPosition::Start);

	auto toL = yield_shared(new Label("To Label", "To"));
	toL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(toL, ContentAlignment::TextStart);

	auto toF = yield_shared(new TextLineField("To Field", "dev@example.com"));
	toF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(toF);

	auto ccL = yield_shared(new Label("Cc Label", "Cc"));
	ccL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(ccL, ContentAlignment::TextStart);

	auto ccF = yield_shared(new TextLineField("Cc Field", ""));
	ccF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(ccF);

	auto bccL = yield_shared(new Label("Bcc Label", "Bcc"));
	bccL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(bccL, ContentAlignment::TextStart);

	auto bccF = yield_shared(new TextLineField("Bcc Field", ""));
	bccF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(bccF);

	auto fromL = yield_shared(new Label("From Label", "From"));
	fromL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(fromL, ContentAlignment::TextStart);

	auto fromF = yield_shared(new TextLineField("From Field", ""));
	fromF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(fromF);

	auto subjectL = yield_shared(new Label("Subject Label", "Subject"));
	subjectL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(subjectL, ContentAlignment::TextStart);

	auto subjectF = yield_shared(new TextLineField("Subject Field", "Unicorn Media Published!"));
	subjectF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(subjectF);

	auto contentL = yield_shared(new Label("Content Label", "Content"));
	contentL->SetAlignment(ContentAlignment::TextStart);
	AddWidget(contentL, ContentAlignment::TextStart);

	auto contentF = yield_shared(new TextField("Content Field", ""));
	contentF->SetAlignment(ContentAlignment::TextStart);
	AddWidget(contentF, true);

	auto sendL = yield_shared(new Label("Send Label", "Send"));
	sendL->SetAlignment(ContentAlignment::CenterBack);
	auto sendButton = yield_shared(new ProcedureButton("Send Button", [](){}));
	sendButton->SetFaceWidget(sendL);
	AddWidget(sendButton, false);
}
