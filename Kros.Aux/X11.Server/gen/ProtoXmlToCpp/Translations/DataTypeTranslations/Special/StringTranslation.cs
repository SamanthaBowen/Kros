using System;
using System.Collections.Generic;
using System.Linq;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class StringTranslation :
		IDataTypeTranslation<X11.IType, Cpp.IType>
	{
		public ProtocolTranslation Protocol { get; private set; }
		public X11.IType X11Type { get; private set; }
		public Cpp.IType CppType { get; private set; }

		public StringTranslation(ProtocolTranslation protocol)
		{
			Protocol = protocol;
			X11Type = Protocol.X11.TypesByName["STR"];
			CppType = protocol.CppEnvironment.StdString;
		}

		public void AppendReadStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobReader, Cpp.Expression inRef)
		{
			var innerBody = body.AddBody();

			var localLength = innerBody.AddDeclareVariable("length", Protocol.CppEnvironment.UInt8).Declaration;

			innerBody.AddStatement(blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call(localLength.Refer()));
			innerBody.AddStatement(inRef.Access(Protocol.CppEnvironment.StdStringResize).Call(localLength.Refer()));

			innerBody.AddStatement
			(
				blobReader.Access(Protocol.Cpp.LowProtocol.BlobReaderRead).Call
					(inRef.Access(Protocol.CppEnvironment.StdStringData).Call(), localLength.Refer())
			);
		}

		public void AppendWriteStatements(Cpp.Body body, Cpp.Expression server, Cpp.Expression blobWriter, Cpp.Expression outValue)
		{
			var lengthExpr = outValue.Access(Protocol.CppEnvironment.StdStringLength).Call();
			var lengthUint8Expr = Protocol.CppEnvironment.UInt8.Construct(lengthExpr);
			var dataExpr = outValue.Access(Protocol.CppEnvironment.StdStringData).Call();

			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(lengthUint8Expr));
			body.AddStatement(blobWriter.Access(Protocol.Cpp.LowProtocol.BlobWriterWrite).Call(dataExpr, lengthExpr));
		}
	}
}
