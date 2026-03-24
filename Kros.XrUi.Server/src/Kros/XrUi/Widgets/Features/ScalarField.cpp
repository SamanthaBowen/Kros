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

#include "ScalarField.hpp"

#include <sstream>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

class ScalarField::TextSource :
	public Source<utf8>
{
	public:
		TextSource(ScalarField *scalarField);

		virtual bool CanGetValue() const override final;
		virtual const utf8 GetValue() const override final;
		virtual const optional<utf8> TryGetValue() const override final;

		virtual bool CanSetValue() const override final;
		virtual void SetValue(const utf8 &value) override final;
		virtual bool TrySetValue(const utf8 &value) override final;

		virtual boost::signals2::connection AddValueChangedHandler(const ValueChangedHandler &handler);
	private:
		ScalarField *mScalarField;

		utf8 ToText(double value, double displayedStep) const;
		optional<utf8> ToText(optional<double> value, double displayedStep) const;
};

ScalarField::TextSource::TextSource(ScalarField *scalarField) :
	mScalarField(scalarField)
{
}

bool ScalarField::TextSource::CanGetValue() const
{
	return mScalarField->GetWrapperSource()->CanGetValue();
}

const utf8 ScalarField::TextSource::GetValue() const
{
	return ToText(mScalarField->GetWrapperSource()->GetValue(), mScalarField->GetDisplayedStep());
}

const optional<utf8> ScalarField::TextSource::TryGetValue() const
{
	return ToText(mScalarField->GetWrapperSource()->TryGetValue(), mScalarField->GetDisplayedStep());
}

bool ScalarField::TextSource::CanSetValue() const
{
	return false;
}

void ScalarField::TextSource::SetValue(const utf8 &value)
{
	throw logic_error("Read-only Source");
}

bool ScalarField::TextSource::TrySetValue(const utf8 &value)
{
	return false;
}

boost::signals2::connection ScalarField::TextSource::AddValueChangedHandler(const ValueChangedHandler &handler)
{
	boost::signals2::scoped_connection displayedStepChangedConnection =
		mScalarField->mDisplayedStepSource.AddValueChangedHandler
		(
			[this, handler](const auto &oldStep, const auto &newStep)
			{
				const auto value = mScalarField->TryGetValue();

				handler(ToText(value, oldStep.value()), ToText(value, newStep.value()));
			}
		);

	return
		mScalarField->GetWrapperSource()->AddValueChangedHandler
		(
			[this, handler, displayedStepChangedConnection { make_shared<boost::signals2::scoped_connection>(move(displayedStepChangedConnection)) }]
			(const auto &o, const auto &n)
			{
				const auto displayedStep = mScalarField->GetDisplayedStep();

				handler(ToText(o, displayedStep), ToText(n, displayedStep));
			}
		);
}

utf8 ScalarField::TextSource::ToText(double value, double displayedStep) const
{
	// TODO: Allow fancy number format stuff.

	const auto precision = max<double>(0, ceil(-log10(displayedStep)));

	ostringstream sstr;

	if (!isinf(precision))
		sstr << fixed << setprecision(precision);
	else
		return std::to_string(value);

	sstr << value;
	return sstr.str();
}

optional<utf8> ScalarField::TextSource::ToText(optional<double> value, double displayedStep) const
{
	if (value)
		return ToText(*value, displayedStep);
	else
		return nullopt;
}

ScalarField::ScalarField() :
	ScalarField("Unnamed Scalar Field")
{
}

ScalarField::ScalarField(utf8 name) :
	ScalarField(move(name), make_shared<StorageSource<double>>(0))
{
}

ScalarField::ScalarField(shared_ptr<Source<double>> source, double displayedStep) :
	ScalarField("Unnamed Scalar Field", move(source), displayedStep)
{
}

ScalarField::ScalarField(utf8 name, shared_ptr<Source<double>> source, double displayedStep) :
	WrapperFeature
	(
		move(name),
		move(source),
		shared_ptr<Source<utf8>>(nullptr)
	),
	mDisplayedStepSource(displayedStep)
{
	mInnerWidget->SetSource(make_unique<TextSource>(this));
}

ScalarField::~ScalarField()
{
	mInnerWidget->SetSource(nullptr);
}

double ScalarField::GetDisplayedStep() const
{
	return mDisplayedStepSource.GetValue();
}

void ScalarField::SetDisplayedStep(double displayedStep)
{
	mDisplayedStepSource.SetValue(displayedStep);
}
