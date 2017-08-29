#include "FpsSign.hpp"

#include <string>

#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Widgets/Features/Sources/FramePolledPropertySource.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;
using namespace Unicorn::Xr::Tests;

FpsSign::FpsSign(const shared_ptr<SimulatorViewer> &viewer) :
	Label
	(
		"FPS Sign",
		shared_ptr<Source<utf8>>(nullptr)
	)
{
	SetSource
	(
		make_shared<FramePolledPropertySource<utf8>>
		(
			[viewer]() -> utf8
			{
				//return "FPS: " + std::to_string(viewer->GetAverageFps());

				//double fps = viewer->GetAverageFps();
				//int fakeRandom = int(fps * 8);

				//if (fakeRandom % 4 == 0)
					return "FPS: " + std::to_string(viewer->GetAverageFps()) + "";
				//else if (fakeRandom % 4 == 1)
				//	return "FPS: " + std::to_string(viewer->GetAverageFps()) + ".";
				//else if (fakeRandom % 4 == 2)
				//	return "FPS: " + std::to_string(viewer->GetAverageFps()) + "..";
				//else// if (fakeRandom % 4 == 3)
				//	return "FPS: " + std::to_string(viewer->GetAverageFps()) + "...";

				/*
				if (const auto caret = viewer->GetCaret())
				{
					const auto selection = caret->GetAttachedSelection();

					if (selection)
						return selection->GetSelected();
					else
						return "<nothing selected>";
				}
				else
					return "<no caret>";
				*/
			},
			nullptr
		)
	);

	//SetSize(0.25, 0.25, 0.05);
	SetAlignment(ContentAlignment::TextStart);
}
