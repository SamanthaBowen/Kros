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

#include "MinorOpcode.hpp"

using namespace std;
using namespace Kros::Aux;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Glx;

string Glx::to_string(MinorOpcode obj)
{
	switch (obj)
	{
		case MinorOpcode::Render:
			return "Render";
		case MinorOpcode::RenderLarge:
			return "RenderLarge";
		case MinorOpcode::CreateContext:
			return "CreateContext";
		case MinorOpcode::DestoryContext:
			return "DestoryContext";
		case MinorOpcode::MakeCurrent:
			return "MakeCurrent";
		case MinorOpcode::IsDirect:
			return "IsDirect";
		case MinorOpcode::QueryVersion:
			return "QueryVersion";
		case MinorOpcode::WaitGl:
			return "WaitGl";
		case MinorOpcode::WaitX:
			return "WaitX";
		case MinorOpcode::CopyContext:
			return "CopyContext";
		case MinorOpcode::SwapBuffers:
			return "SwapBuffers";
		case MinorOpcode::UseXFont:
			return "UseXFont";
		case MinorOpcode::CreateGlxPixmap:
			return "CreateGlxPixmap";
		case MinorOpcode::GetVisualConfigs:
			return "GetVisualConfigs";
		case MinorOpcode::DestoryGlxPixmap:
			return "DestoryGlxPixmap";
		case MinorOpcode::VendorPrivate:
			return "VendorPrivate";
		case MinorOpcode::VendorPrivateWithReply:
			return "VendorPrivateWithReply";
		case MinorOpcode::QueryExtensionsString:
			return "QueryExtensionsString";
		case MinorOpcode::QueryServerString:
			return "QueryServerString";
		case MinorOpcode::ClientInfo:
			return "ClientInfo";
		case MinorOpcode::GetFBConfigs:
			return "GetFBConfigs";
		case MinorOpcode::CreatePixmap:
			return "CreatePixmap";
		case MinorOpcode::DestroyPixmap:
			return "DestroyPixmap";
		case MinorOpcode::CreateNewContext:
			return "CreateNewContext";
		case MinorOpcode::QueryContext:
			return "QueryContext";
		case MinorOpcode::MakeContextCurrent:
			return "MakeContextCurrent";
		case MinorOpcode::CreatePbuffer:
			return "CreatePbuffer";
		case MinorOpcode::DestroyPbuffer:
			return "DestroyPbuffer";
		case MinorOpcode::GetDrawableAttributes:
			return "GetDrawableAttributes";
		case MinorOpcode::ChangeDrawableAttributes:
			return "ChangeDrawableAttributes";
		case MinorOpcode::CreateWindow:
			return "CreateWindow";
		case MinorOpcode::DeleteWindow:
			return "DeleteWindow";
		case MinorOpcode::SetClientInfoARB:
			return "SetClientInfoARB";
		case MinorOpcode::CreateContextAttribsARB:
			return "CreateContextAttribsARB";
		case MinorOpcode::SetClientInfo2ARB:
			return "SetClientInfo2ARB";
	}

	return "Unknown(" + std::to_string(int(obj)) + ")";
}
