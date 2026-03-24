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
using System.Linq;

namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class EventOriginalTypeTranslation :
		StructoidTranslation<X11.EventOriginalType, Cpp.GlobalClass>
	{
		public EventOriginalTypeTranslation(ProtocolTranslation protocol, X11.EventOriginalType x11) :
			this(protocol, x11, protocol.GetCppId(x11))
		{
		}

		internal EventOriginalTypeTranslation(ProtocolTranslation protocol, X11.EventOriginalType x11, Cpp.Identifier aliasId) :
			base(protocol, x11, protocol.Cpp.Protocol.Definition.CreateClass(aliasId))
		{
			CppType.Definition.AddBase(protocol.Cpp.KrosAuxX11.ProtocolEvent);

			TranslateMembers();
		}
	}
}
