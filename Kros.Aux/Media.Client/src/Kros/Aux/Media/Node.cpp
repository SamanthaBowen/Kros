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

#include "Node.hpp"

using namespace std;
using namespace Kros::Aux::Media;

unique_ptr<SinkPin> Node::CreateSinkPin(function<void (unique_ptr<InStream>)> openHandler)
{
	return unique_ptr<SinkPin>(new SinkPin(this, move(openHandler)));
}

unique_ptr<SourcePin> Node::CreateSourcePin(function<void (unique_ptr<OutStream>)> openHandler)
{
	return unique_ptr<SourcePin>(new SourcePin(this, move(openHandler)));
}
