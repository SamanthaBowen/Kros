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

#include "Vlc.hpp"

using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

namespace
{
	struct InstanceHolder
	{
		libvlc_instance_t* Instance;

		InstanceHolder();
		~InstanceHolder();
	};

	InstanceHolder::InstanceHolder() :
		Instance(libvlc_new(0, nullptr))
	{
	}

	InstanceHolder::~InstanceHolder()
	{
		libvlc_release(Instance);
	}
}

libvlc_instance_t* detail::GetVlcInstance()
{
	static InstanceHolder gInstanceHolder;

	return gInstanceHolder.Instance;
}
