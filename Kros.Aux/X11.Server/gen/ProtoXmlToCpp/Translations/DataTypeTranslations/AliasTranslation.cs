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
	public class AliasTranslation :
		IDataTypeTranslation<X11.TypeAlias, Cpp.GlobalClass>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.TypeAlias X11Type { get; private set; }
		public Cpp.GlobalClass CppType { get; private set; }

		private IDataTypeTranslation<X11.IType, Cpp.IType> mValueTypeTranslation;
		private Cpp.IDeclaredMemberVariable mValueVariable;

		public AliasTranslation(ProtocolTranslation protocol, X11.TypeAlias x11)
		{
			Protocol = protocol;

			X11Type = x11;
			CppType = protocol.Cpp.Protocol.Definition.CreateStruct(protocol.GetCppId(x11));
			CppType.Define();

			mValueTypeTranslation = protocol.GetTranslation(x11.Alias);
			mValueVariable =
				CppType.Definition.CreateVariable("mValue", mValueTypeTranslation.CppType, Accessibility.Private);
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			mValueTypeTranslation.AppendReadStatements(body, server, blobReader, mValueTypeTranslation.CppType.MakeReferenceType().Construct(inRef));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			mValueTypeTranslation.AppendWriteStatements(body, server, blobWriter, mValueTypeTranslation.CppType.Construct(outValue));
		}
	}
}
