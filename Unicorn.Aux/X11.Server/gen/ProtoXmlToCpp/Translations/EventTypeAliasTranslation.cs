using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class EventTypeAliasTranslation :
		IDataTypeTranslation<X11.EventTypeAlias, Cpp.GlobalClass>
	{
		EventOriginalTypeTranslation mCopy;

		public ProtocolTranslation Protocol { get; private set; }
		public X11.EventTypeAlias X11Type { get; private set; }

		public Cpp.GlobalClass CppType => mCopy.CppType;

		public EventTypeAliasTranslation(ProtocolTranslation protocol, X11.EventTypeAlias x11)
		{
			Protocol = protocol;
			X11Type = x11;

			mCopy = new EventOriginalTypeTranslation(protocol, X11Type.Alias, Protocol.GetCppId(X11Type));
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			mCopy.AppendReadStatements(body, server, blobReader, inRef);
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			mCopy.AppendWriteStatements(body, server, blobWriter, outValue);
		}
	}
}
