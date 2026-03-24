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

#include "GeneralContentProvider.hpp"

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	int Rank(errc error)
	{
		switch (error)
		{
			// Accessed
			case errc(0):
				return 0xff;
			// Scheme or Protocol Not Supported
			case errc::protocol_not_supported:
				return 0x00;
			// Arguments Not Supported
			case errc::address_family_not_supported:
			case errc::argument_out_of_domain:
			case errc::destination_address_required:
				return 0x10;
			// Internal Errors
			case errc::address_in_use:
			case errc::address_not_available:
			case errc::already_connected:
			case errc::argument_list_too_long:
			case errc::bad_address:
			case errc::bad_file_descriptor:
			case errc::bad_message:
			case errc::broken_pipe:
			case errc::connection_already_in_progress:
				return 0x20;
			// Host Not Reached
			case errc::connection_aborted:
			case errc::connection_refused:
			case errc::connection_reset:
			case errc::device_or_resource_busy:
			case errc::host_unreachable:
			case errc::network_down:
			case errc::network_unreachable:
				return 0x30;
			// Relative Path Not Supported
			case errc::filename_too_long:
				return 0x40;
			// Resource Not Reached
			case errc::no_such_file_or_directory:
				return 0x50;
			// Failed to Access Resource
			case errc::permission_denied:
			case errc::read_only_file_system:
				return 0x60;
			// Resource Not Supported
			case errc::file_too_large:
				return 0x70;
			// Operation Not Supported
			case errc::cross_device_link:
				return 0x80;
			
			// TODO: ?
			//case errc::directory_not_empty:
			//case errc::executable_format_error:
			//case errc::file_exists:
			//case errc::function_not_supported:
			//case errc::identifier_removed:
			//case errc::illegal_byte_sequence:
			//...
			//case errc::message_size:
			//case errc::network_reset:
			//case errc::no_buffer_space:
			//...
			//case errc::no_such_device
			//case errc::no_such_process
			//...
			//case errc::owner_dead
			//case errc::protocol_error
			//case errc::resource_deadlock_would_occur
			//...
			//case errc::wrong_protocol_type
		}
		
		return 0xe0;
	}
	
	error_code SelectError(error_code l, error_code r)
	{
		if (l.category() == generic_category())
		{
			if (r.category() == generic_category())
			{
				if (Rank(errc(r.value())) > Rank(errc(l.value())))
					return r;
				else
					return l;
			}
			else
				return r;
		}
		else
			return l;
	}
}

GeneralContentProvider::GeneralContentProvider(const Domain* domain) :
	mDomain(domain)
{
}

error_or<ContentGetAccess> GeneralContentProvider::Get(const ContentRequest& request) const
{
	error_code error = make_error_code(errc::protocol_not_supported);
	
	{
		optional<ContentGetAccess> result;

		mDomain->mContentProviders.visit_while
		(
			[&](const auto& contentProvider)
			{
				auto value = contentProvider->Get(request);
		
				if (value)
				{
					result = move(value.value());
					return false;
				}
				else
				{
					error = SelectError(error, value.error());
					return true;
				}
			}
		);

		if (result)
			return *result;
	}

	if (const auto parentDomain = mDomain->mParent.lock())
	{
		auto value = parentDomain->GetGeneralContentProvider().Get(request);
		
		if (value)
			return value.value();
		else
			error = SelectError(error, value.error());
	}
	
	return error;
}
