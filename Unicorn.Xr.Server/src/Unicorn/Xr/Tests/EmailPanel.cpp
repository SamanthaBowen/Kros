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
	toL->SetIsAutoSizedArea(true);
	AddWidget(toL, ContentAlignment::TextStart, false);

	auto toF = yield_shared(new TextLineField("To Field", "dev@example.com"));
	toF->SetAlignment(ContentAlignment::TextStart);
	toF->SetIsAutoSizedArea(true);
	AddWidget(toF, true);

	auto ccL = yield_shared(new Label("Cc Label", "Cc"));
	ccL->SetIsAutoSizedArea(true);
	AddWidget(ccL, ContentAlignment::TextStart, false);

	auto ccF = yield_shared(new TextLineField("Cc Field", ""));
	ccF->SetAlignment(ContentAlignment::TextStart);
	ccF->SetIsAutoSizedArea(true);
	AddWidget(ccF, true);

	auto bccL = yield_shared(new Label("Bcc Label", "Bcc"));
	bccL->SetIsAutoSizedArea(true);
	AddWidget(bccL, ContentAlignment::TextStart, false);

	auto bccF = yield_shared(new TextLineField("Bcc Field", ""));
	bccF->SetAlignment(ContentAlignment::TextStart);
	bccF->SetIsAutoSizedArea(true);
	AddWidget(bccF, true);

	auto fromL = yield_shared(new Label("From Label", "From"));
	fromL->SetIsAutoSizedArea(true);
	AddWidget(fromL, ContentAlignment::TextStart, false);

	auto fromF = yield_shared(new TextLineField("From Field", ""));
	fromF->SetAlignment(ContentAlignment::TextStart);
	fromF->SetIsAutoSizedArea(true);
	AddWidget(fromF, true);

	auto subjectL = yield_shared(new Label("Subject Label", "Subject"));
	subjectL->SetIsAutoSizedArea(true);
	AddWidget(subjectL, ContentAlignment::TextStart, false);

	auto subjectF = yield_shared(new TextLineField("Subject Field", "Unicorn Media Published!"));
	subjectF->SetAlignment(ContentAlignment::TextStart);
	subjectF->SetIsAutoSizedArea(true);
	AddWidget(subjectF, true);

	auto contentL = yield_shared(new Label("Content Label", "Content"));
	contentL->SetIsAutoSizedArea(true);
	AddWidget(contentL, ContentAlignment::TextStart, false);

	auto contentF = yield_shared(new TextField("Content Field", ""));
	contentF->SetAlignment(ContentAlignment::TextStart);
	contentF->SetIsAutoSizedArea(false);
	AddWidget(contentF, true);

	auto sendL = yield_shared(new Label("Send Label", "Send"));
	sendL->SetAlignment(ContentAlignment::CenterBack);
	sendL->SetIsAutoSizedArea(true);
	auto sendButton = yield_shared(new ProcedureButton("Send Button", [](){}));
	sendButton->SetFaceWidget(sendL);
	sendButton->SetIsAutoSizedArea(true);
	AddWidget(sendButton, true);
}
