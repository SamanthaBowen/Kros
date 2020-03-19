#include "ClockStatus.hpp"

#include <sstream>

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Xr/Sources/FramePolledPropertySource.hpp>

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;

namespace
{
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}

	constexpr auto Grey 		= FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
	constexpr auto DogerBlue	= FromRgb(Rgb<uint8_t>(0x1E, 0x90, 0xFF));
}

ClockStatus::ClockStatus()  :
	mContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mTimeofdayLabel(make_unique<Label>("Time of Day Label")),
	mDateLabel(make_unique<Label>("Date Label"))
{
	SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				ColorStyleSpec
				{
					ColoraSpec::Unspecified,	// Foreground
					//ColoraSpec::Unspecified,	// Background
					Colora(DogerBlue),			// Background	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					Colora(DogerBlue)			// Accent
				}
			}
		}
	);

	mDatetimeSource = make_shared<FramePolledPropertySource<system_clock::time_point>>(system_clock::now);

	mDatetimeChangedConnection =
		mDatetimeSource->AddValueChangedHandler
		(
			[this](const auto &o, const auto &n)
			{
				if (n)
				{
					const system_clock::time_point datetime = *n;
					const time_t datetimeTt = system_clock::to_time_t(datetime);

					if (const tm *localtimeResult = localtime(&datetimeTt))
					{
						const tm lt = *localtimeResult;

						ostringstream timeofdayS;
						timeofdayS << setfill('0');
						timeofdayS << lt.tm_hour;
						timeofdayS << ":";
						timeofdayS << setw(2) << lt.tm_min;
						timeofdayS << ":";
						timeofdayS << setw(2) << lt.tm_sec;

 						// TODO: DST
						mTimeofdayLabel->SetValue(timeofdayS.str());

						ostringstream dateS;

						switch (lt.tm_wday)
						{
							case 0:
								dateS << "Sunday"; break;
							case 1:
								dateS << "Monday"; break;
							case 2:
								dateS << "Tuesday"; break;
							case 3:
								dateS << "Wednesday"; break;
							case 4:
								dateS << "Thursday"; break;
							case 5:
								dateS << "Friday"; break;
							case 6:
								dateS << "Saturday"; break;
						}

						dateS << ", ";
						dateS << lt.tm_mday;
						dateS << " ";

						switch (lt.tm_mon)
						{
							case 0:
								dateS << "January"; break;
							case 1:
								dateS << "February"; break;
							case 2:
								dateS << "March"; break;
							case 3:
								dateS << "April"; break;
							case 4:
								dateS << "May"; break;
							case 5:
								dateS << "June"; break;
							case 6:
								dateS << "July"; break;
							case 7:
								dateS << "August"; break;
							case 8:
								dateS << "September"; break;
							case 9:
								dateS << "October"; break;
							case 10:
								dateS << "November"; break;
							case 11:
								dateS << "Decemeber"; break;
						}

						dateS << " ";
						dateS << lt.tm_year;

						mDateLabel->SetValue(dateS.str());
					}
					else
						mDateLabel->SetValue("localtime fail");
				}
				else
				{
					mDateLabel->SetValue("bad datetime source");
				}
			}
		);

	SetInnerWidget(mContainer.get());
	mContainer->AddWidget(mTimeofdayLabel.get());
	mContainer->AddWidget(mDateLabel.get());

	mTimeofdayLabel->SetValue("H:MM:SS");
	mDateLabel->SetValue("Dayofweek, D Month Y");
}
