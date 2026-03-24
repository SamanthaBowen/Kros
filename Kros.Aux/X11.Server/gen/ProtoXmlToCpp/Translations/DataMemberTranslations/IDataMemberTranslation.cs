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
	public interface IDataMemberTranslation
	{
		X11.Member X11Member { get; }

		void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inStructRef);
		void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outStructValue);
	}

	public interface IDataMemberTranslation<out TX11Member> :
		IDataMemberTranslation
		where TX11Member : X11.Member
	{
		new TX11Member X11Member { get; }
	}
}
