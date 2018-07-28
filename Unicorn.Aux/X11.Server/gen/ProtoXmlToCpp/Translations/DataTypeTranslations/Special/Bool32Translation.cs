using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class Bool32Translation :
		IDataTypeTranslation<X11.IType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		public Bool32Translation(ProtocolTranslation protocol)
		{
			Protocol = protocol;
			X11Type = Protocol.X11.TypesByName["BOOL32"];
			CppType = protocol.CppEnvironment.Bool;
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var innerBody = body.AddBody();
			var localIntermediate = innerBody.AddDeclareVariable("bool32", Protocol.CppEnvironment.UInt32).Declaration;

			innerBody.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(localIntermediate.Refer()));
			innerBody.AddStatement(inRef.MakeAssign(Protocol.CppEnvironment.Bool.Construct(localIntermediate.Refer())));
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var intermediateExpr = Protocol.CppEnvironment.UInt32.Construct(outValue);

			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(intermediateExpr));
		}
	}
}
