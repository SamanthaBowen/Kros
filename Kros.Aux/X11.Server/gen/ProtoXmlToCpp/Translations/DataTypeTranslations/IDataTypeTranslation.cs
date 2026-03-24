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

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public interface IDataTypeTranslation<out TX11Type, out TCppType>
		where TX11Type : X11.IType
        where TCppType : Cpp.IType
	{
		ProtocolTranslation Protocol { get; }
		TX11Type X11Type { get; }
		TCppType CppType { get; }

		void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef);
		void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue);
	}
}
