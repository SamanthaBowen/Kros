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

#include "FeatureBase.hpp"

using namespace std;

using namespace Kros::Utils::Text;
using namespace Kros::Aux::Editing;

using namespace Kros::XrUi::Widgets::Features;

FeatureBase::FeatureBase(const utf8 &name) :
	Widget(name),
	mSuperfeature(),
	mUndoRedoHistory(make_shared<UndoRedoHistory>())
{
}

shared_ptr<UndoRedoHistory> FeatureBase::GetUndoRedoHistory()
{
	if (mUndoRedoHistory)
		return mUndoRedoHistory;
	else if (auto superfeature = mSuperfeature.lock())
		return superfeature->GetUndoRedoHistory();
	else
		return nullptr;
}
