/*
	ProtoXmlToCpp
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

using System;
using System.Collections.Generic;
using System.Linq;

using Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class EventTypeAliasTranslation :
		IDataTypeTranslation<X11.EventTypeAlias, Cpp.GlobalClass>
	{
		EventOriginalTypeTranslation mCopy;

		public ProtocolTranslation Protocol { get; private set; }
		public X11.EventTypeAlias X11Type { get; private set; }

		public Cpp.GlobalClass CppType => mCopy.CppType;

		public EventTypeAliasTranslation(ProtocolTranslation protocol, X11.EventTypeAlias x11)
		{
			Protocol = protocol;
			X11Type = x11;

			mCopy = new EventOriginalTypeTranslation(protocol, X11Type.Alias, Protocol.GetCppId(X11Type));
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			mCopy.AppendReadStatements(body, server, blobReader, inRef);
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			mCopy.AppendWriteStatements(body, server, blobWriter, outValue);
		}
	}
}
