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
	public class RequestTypeTranslation :
		StructoidTranslation<X11.RequestType, Cpp.GlobalClass>
	{
		public RequestTypeTranslation(ProtocolTranslation protocol, X11.RequestType x11) :
			base(protocol, x11, protocol.Cpp.Protocol.Definition.CreateClass(protocol.GetCppId(x11)))
		{
			CppType.Definition.AddBase(protocol.Cpp.KrosAuxX11.ProtocolRequest);

			var replyTypesCount = X11Type.ReplyTypes.Count();

			if (replyTypesCount > 0)
			{
				if (replyTypesCount == 1)
					Translate(X11Type.ReplyTypes.First());
				else
				{
					throw new NotImplementedException();

					/*
					foreach (var replyType in mX11.ReplyTypes)
						Visit(replyType);
					*/
				}
			}

			TranslateMembers();
		}

		private void Translate(X11.ReplyType replyType)
		{
			var replyTypeCpp = new ReplyTypeTranslation(this, replyType);
		}
	}
}
