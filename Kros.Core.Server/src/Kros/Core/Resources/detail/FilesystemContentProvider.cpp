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


#include "FilesystemContentProvider.hpp"

#include <filesystem>
#include <fstream>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	string Decode(utf8_view segmentEncoded)
	{
		const string segmentDecoded = uri::percent_decode(segmentEncoded);
		
		string result;
		result.reserve(segmentDecoded.length());
		
		for (const char codeUnit : segmentDecoded)
		{
			if (codeUnit == filesystem::path::preferred_separator)
				result.append(uri::percent_encode(utf8 { codeUnit }));
			else
				result.push_back(codeUnit);
		}
		
		return result;
	}
	
	filesystem::path MakeFilesystemPath(uripath_view uriPath)
	{
		filesystem::path result;
		
		if (uriPath.is_absolute())
			result = filesystem::path("/");
		
		for (const auto& segmentEncoded : uriPath.segments_encoded())
			result /= Decode(segmentEncoded);
		
		return result;
	}
}

error_or<ContentGetAccess> FilesystemContentProvider::Get(const ContentRequest& request) const
{
	const auto& identifier = request.Identifier;
	
	if (identifier.GetScheme() == u8"file")
	{
		if (!identifier.GetAuthority())
		{
			error_code error;
			
			filesystem::directory_entry entry(MakeFilesystemPath(identifier.GetPath()));
			ContentInfo info { entry.file_size(error) };
			
			if (error)
				return error;
			
			auto stream = make_shared<ifstream>();
			
			stream->exceptions(ifstream::failbit);
			
			try
			{
				stream->open(entry.path(), ios_base::in | ios_base::binary);
				return ContentGetAccess(move(info), move(stream));
			}
			catch (const ios_base::failure& ex)
			{
				return ex.code();
			}
		}
		else
			return make_error_code(errc::argument_out_of_domain);
	}
	else
		return make_error_code(errc::protocol_not_supported);
}
