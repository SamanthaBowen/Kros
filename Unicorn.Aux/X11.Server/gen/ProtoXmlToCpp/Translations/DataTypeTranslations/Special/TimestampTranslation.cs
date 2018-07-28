using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class TimestampTranslation :
		IDataTypeTranslation<X11.IType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		public TimestampTranslation(ProtocolTranslation protocol)
		{
			Protocol = protocol;
			X11Type = Protocol.X11.TypesByName["TIMESTAMP"];
			CppType = protocol.CppEnvironment.StdChronoSteadyClockTimePoint;
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var innerBody = body.AddBody();
			var localTimestamp = innerBody.AddDeclareVariable("timestamp", Protocol.Cpp.UnicornAuxX11.DetailTimestamp).Declaration;

			innerBody.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(localTimestamp.Refer()));
			innerBody.AddStatement(inRef.MakeAssign(server.Access(Protocol.Cpp.UnicornAuxX11.ServerDeserialize).Call(localTimestamp.Refer())));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var timestampExpr = server.Access(Protocol.Cpp.UnicornAuxX11.ServerSerialize).Call(outValue);

			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(timestampExpr));
		}
	}
}
