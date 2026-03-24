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
	public class EnumTranslation :
		IDataTypeTranslation<X11.Enum, Cpp.IDeclaredEnum>
	{
		// TODO: global std::string to_string(GeneratedEnum obj);

		public ProtocolTranslation Protocol { get; private set; }
		public X11.Enum X11Type { get; private set; }
		public Cpp.IDeclaredEnum CppType { get; private set; }

		internal EnumTranslation(ProtocolTranslation protocol, X11.Enum x11)
		{
			Protocol = protocol;
			X11Type = x11;
			CppType = protocol.Cpp.KrosAuxX11.Namespace.Definition.CreateEnumClass(protocol.GetCppId(x11));
			CppType.Define();

			foreach (var value in x11.Values)
			{
				switch (value.Type)
				{
					case X11.EnumValueType.Bit:
						CppType.Definition.AddValue(value.Name, 1 << value.Value);
						break;
					case X11.EnumValueType.Value:
						CppType.Definition.AddValue(value.Name, value.Value);
						break;
					default:
						throw new InvalidOperationException();
				}				
			}
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			throw new NotSupportedException();
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			throw new NotSupportedException();
		}
	}
}
