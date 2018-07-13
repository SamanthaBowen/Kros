using System;
using System.Linq;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class RequestTypeTranslation :
		StructoidTranslation<X11.RequestType, Cpp.GlobalClass>
	{
		public RequestTypeTranslation(ProtocolTranslation protocol, X11.RequestType x11) :
			base(protocol, x11, protocol.CppProtocolNamespace.Definition.CreateStruct(protocol.GetCppId(x11)))
		{
			Cpp.Definition.AddBase(protocol.CppRequestClass);

			var replyTypesCount = X11.ReplyTypes.Count();

			if (replyTypesCount > 0)
			{
				if (replyTypesCount == 1)
					Translate(X11.ReplyTypes.First());
				else
				{
					throw new NotImplementedException();

					/*
					foreach (var replyType in mX11.ReplyTypes)
						Visit(replyType);
					*/
				}
			}

			foreach (var member in X11.Members)
				Translate(member);
		}

		private void Translate(X11.ReplyType replyType)
		{
			var replyTypeCpp = new ReplyTypeTranslation(this, replyType);
		}
	}
}
