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
	public class XidTypeTranslation :
		IDataTypeTranslation<X11.XidType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.XidType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		private Cpp.GlobalClass mCppClass;

		public XidTypeTranslation(ProtocolTranslation protocol, X11.XidType x11)
		{
			Protocol = protocol;

			X11Type = x11;
			mCppClass = protocol.Cpp.Protocol.Definition.CreateClass(protocol.GetCppId(x11));
			CppType = mCppClass.MakePointerType();
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			// TODO: Implement for real.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			// TODO: Implement for real.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
