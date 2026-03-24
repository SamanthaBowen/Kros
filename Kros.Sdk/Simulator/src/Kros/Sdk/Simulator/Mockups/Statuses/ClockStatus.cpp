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

#include "ClockStatus.hpp"

#include <sstream>
#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Sources/FramePolledPropertySource.hpp>

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;

ClockStatus::ClockStatus() :
	StatusSection("Clock Status", DodgerBlue),
	mContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mTimeofdayLabel(make_unique<Label>("Time of Day Label")),
	mDateLabel(make_unique<Label>("Date Label"))
{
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

 						// TODO: DST, but only if ambiguous.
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
						dateS << lt.tm_year + 1900;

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
