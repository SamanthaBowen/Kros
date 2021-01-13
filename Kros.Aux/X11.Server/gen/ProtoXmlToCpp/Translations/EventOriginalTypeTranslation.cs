using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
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
			CppType.Definition.AddBase(protocol.Cpp.UnicornAuxX11.ProtocolEvent);

			TranslateMembers();
		}
	}
}
