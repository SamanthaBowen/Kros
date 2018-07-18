using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class PrimitiveTranslation :
		IDataTypeTranslation<X11.Primitive, Cpp.Primitive>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.Primitive X11Type { get; private set; }
		public Cpp.Primitive CppType { get; private set; }

		public PrimitiveTranslation(ProtocolTranslation protocol, X11.Primitive x11, Cpp.Primitive cpp)
		{
			Protocol = protocol;

			X11Type = x11;
			CppType = cpp;
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			body.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(inRef));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(outValue));
		}
	}
}
