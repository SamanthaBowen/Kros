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

#include "uri.hpp"

#include <uriparser/Uri.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

// IETF RFC 3986
// IETF RFC 3987

// TODO: Use https://github.com/uriparser/uriparser and deal with IRIs later.

namespace
{
	const auto& gClassic = locale::classic();
	
	bool ishexdigit(char codeUnit)
	{
		if (('0' <= codeUnit) and (codeUnit <= '9'))
			return true;
		else if (('A' <= codeUnit) and (codeUnit <= 'F'))
			return true;
		else if (('a' <= codeUnit) and (codeUnit <= 'f'))
			return true;
		else
			return false;
	}
	
	uint8_t ParseHexDigit(char codeUnit)
	{
		if (('0' <= codeUnit) and (codeUnit <= '9'))
			return codeUnit - '0';
		else if (('A' <= codeUnit) and (codeUnit <= 'F'))
			return (codeUnit - 'A') + 0xA;
		else if (('a' <= codeUnit) and (codeUnit <= 'f'))
			return (codeUnit - 'a') + 0xA;
		else
			throw invalid_argument("Character is not a supported hex digit.");
	}
	
	char PrintHexDigit(uint8_t value)
	{
		if (value < 0xA)
			return '0' + value;
		else
			return 'A' + (value - 0xA);
	}
}

utf8 uri::percent_decode(utf8_view encoded)
{
	utf8 decoded;
	
	const size_t encodedLength = encoded.size(); 
	
	size_t decodedLength = 0;
	{
		size_t i = 0;
		
		while (i < encodedLength)
		{
			++decodedLength;
			
			if (encoded[i] == '%')
				i += 3;
			else
				++i;
		}
		
		if (i != encodedLength)
			throw invalid_argument("Invalid percent encoding.");
	}
	
	decoded.reserve(decodedLength);
	
	{
		size_t i = 0;
		
		while (i < encodedLength)
		{
			if (encoded[i] == '%')
			{
				decoded.push_back(char(ParseHexDigit(encoded[i + 1]) * 0x10 + ParseHexDigit(encoded[i + 2])));
				i += 3;
			}
			else
			{
				decoded.push_back(encoded[i]);
				++i;
			}
		}
	}
	
	return decoded;
}

uri::uri(const filesystem::path& fsPath)
{
	// TODO: Assert all filesystem::paths are POSIX FS paths.

	const auto fsPathStr = fsPath.native();
	const auto uriBufferLength = (fsPath.is_absolute() ? 7 : 0) + 3 * fsPathStr.size() + 1;
	vector<char> uriBuffer(uriBufferLength);

	uriUnixFilenameToUriStringA(fsPathStr.c_str(), uriBuffer.data());

	// Defensive programming.
	uriBuffer[uriBuffer.size() - 1] = '\0';

	mValue = utf8(uriBuffer.data());
}

uri::operator filesystem::path() const
{
	if (scheme() == "file")
	{
		if (const auto auth = authority())
		{
			if (!(auth->host() == "" or auth->host() == "localhost"))
				throw logic_error("C++ filesystem paths do not currently support non-localhost hosts.");
		}

		if (query_encoded() or fragment_encoded())
			throw logic_error("C++ filesystem paths do not support URI queries or fragments.");

		const auto uriPath = path();
		filesystem::path fsPath = uriPath.is_absolute() ? "/" : filesystem::path();

		for (const auto& segmentEncoded : uriPath.segments_encoded())
		{
			auto segmentDecoded = percent_decode(segmentEncoded);

			if (segmentDecoded.find('/') != string::npos or segmentDecoded.find(filesystem::path::preferred_separator) != string::npos)
				throw logic_error("File separators in file path segments are not supported.");

			fsPath /= string_view(segmentDecoded);
		}

		return fsPath;
	}
	else
		throw logic_error("URI does not have the file scheme.");
}

utf8 uri::percent_encode(utf8_view decoded)
{
	utf8 encoded;
	
	const size_t decodedLength = decoded.size(); 
	
	size_t encodedLength = 0;
	
	for (const char codeUnit : string_view(decoded))
	{
		if (isalnum(codeUnit, gClassic))
			encodedLength += 1;
		else if ((codeUnit == '-') or (codeUnit == '.') or (codeUnit == '_') or (codeUnit == '~'))
			encodedLength += 1;
		else
			encodedLength += 3;
	}
	
	encoded.reserve(encodedLength);
	
	{
		size_t i = 0;
		
		for (const char codeUnit : string_view(decoded))
		{
			if
			(
				isalnum(codeUnit, gClassic) or
				(codeUnit == '-') or (codeUnit == '.') or (codeUnit == '_') or (codeUnit == '~')
			)
				encoded.push_back(codeUnit);
			else
			{
				encoded.push_back('%');
				encoded.push_back(PrintHexDigit(uint8_t(codeUnit) / 0x10));
				encoded.push_back(PrintHexDigit(uint8_t(codeUnit) % 0x10));
			}
		}
	}
	
	return encoded;
}

uri::uri(utf8 value) :
	mValue(std::move(value))
{
	UriUriA uri;
	
	if (uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr) != 0)
	{
		// According to uriparser's documentation, freeing is not required when parsing failed.
		throw invalid_argument("Failed to parse URI.");
	}
	
	uriFreeUriMembersA(&uri);
}

utf8_view uri::scheme() const
{
	utf8_view result;
	
	UriUriA uri;
	uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr);
	
	result = utf8_view((const char8_t*)uri.scheme.first, uri.scheme.afterLast - uri.scheme.first);
	
	uriFreeUriMembersA(&uri);
	
	return result;
}

optional<uriauthority_view> uri::authority() const
{
	optional<uriauthority_view> result;
	
	UriUriA uri;
	uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr);
	
	if ((uri.hostText.first == nullptr) or (uri.hostText.afterLast == nullptr))
		result = nullopt;
	else
	{
		result = uriauthority_view();
		
		result->mHostText = utf8_view((const char8_t*)uri.hostText.first, uri.hostText.afterLast - uri.hostText.first);
		
		if ((uri.userInfo.first != nullptr) and (uri.userInfo.afterLast != nullptr))
			result->mUserInfo = utf8_view((const char8_t*)uri.userInfo.first, uri.userInfo.afterLast - uri.userInfo.first);
		
		if ((uri.portText.first != nullptr) and (uri.portText.afterLast != nullptr))
			result->mPortText = utf8_view((const char8_t*)uri.portText.first, uri.portText.afterLast - uri.portText.first);
	}
	
	uriFreeUriMembersA(&uri);
	
	return result;
}

uripath_view uri::path() const
{
	uripath_view result;
	
	UriUriA uri;
	uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr);
	
	result.mIsAbsolute = uri.absolutePath;
	
	for (auto segment = uri.pathHead; segment != nullptr; segment = segment->next)
	{
		// TODO: Refactor function to convert from uriparser's UriTextRangeA to utf8_view.
		result.mSegments.emplace_back
		(
			utf8_view((const char8_t*)segment->text.first, segment->text.afterLast - segment->text.first)
		);
		
		// In case uriparser optimizes weirdly.
		if (segment == uri.pathTail)
			break;
	}
	
	uriFreeUriMembersA(&uri);
	
	return result;
}

optional<utf8_view> uri::query_encoded() const
{
	optional<utf8_view> result;
	
	UriUriA uri;
	uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr);
	
	if ((uri.query.first == nullptr) or (uri.query.afterLast == nullptr))
		result = nullopt;
	else
		result = utf8_view((const char8_t*)uri.query.first, uri.query.afterLast - uri.query.first);
	
	uriFreeUriMembersA(&uri);
	
	return result;
}

optional<utf8_view> uri::fragment_encoded() const
{
	optional<utf8_view> result;
	
	UriUriA uri;
	uriParseSingleUriA(&uri, mValue.char_c_str(), nullptr);
	
	if ((uri.fragment.first == nullptr) or (uri.fragment.afterLast == nullptr))
		result = nullopt;
	else
		result = utf8_view((const char8_t*)uri.fragment.first, uri.fragment.afterLast - uri.fragment.first);
	
	uriFreeUriMembersA(&uri);
	
	return result;
}
