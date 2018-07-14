using System;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class ReplyTypeTranslation :
		StructoidTranslation<X11.ReplyType, Cpp.DeclaredMemberClass>
	{
		public ReplyTypeTranslation(RequestTypeTranslation requestType, X11.ReplyType x11) :
			base(requestType.Protocol, x11, requestType.CppType.Definition.CreateClass("Reply", ProtoXmlToCpp.Cpp.Accessibility.Public))
		{
			CppType.Definition.AddBase(requestType.Protocol.Cpp.UnicornAuxX11.ProtocolReply);

			foreach (var member in X11Type.Members)
				Translate(member);
		}
	}
}
