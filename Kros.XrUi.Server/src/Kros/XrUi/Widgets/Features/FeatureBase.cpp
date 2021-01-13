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
