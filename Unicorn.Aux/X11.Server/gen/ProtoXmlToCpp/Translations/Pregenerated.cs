using System;
using System.Collections.Generic;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class Pregenerated
	{
		private Cpp.Environment mEnvironment;

		public PregeneratedUnicornAuxX11 UnicornAuxX11 { get; private set; }

		public PregeneratedLowProtocol LowProtocol
		{
			get
			{
				return UnicornAuxX11.LowProtocol;
			}
		}

		public Namespace Protocol
		{
			get
			{
				return UnicornAuxX11.Protocol;
			}
		}

		public Pregenerated(Cpp.Environment environment)
		{
			mEnvironment = environment;

			var uax11 = new Namespace("Unicorn").Define().CreateNamespace("Aux").Define().CreateNamespace("X11");
			uax11.Define();
			UnicornAuxX11 = new PregeneratedUnicornAuxX11(mEnvironment, uax11);
		}
	}

	public class PregeneratedUnicornAuxX11
	{
		public readonly Namespace Namespace;

		public PregeneratedLowProtocol LowProtocol { get; private set; }

		public readonly Namespace Protocol;
		public readonly GlobalClass ProtocolRequest;
		public readonly GlobalClass ProtocolResponse;
		public readonly GlobalClass ProtocolReply;
		public readonly GlobalClass ProtocolEvent;
		public readonly GlobalClassTemplate ProtocolAlternative;

		internal PregeneratedUnicornAuxX11(Cpp.Environment env, Namespace unicornAuxX11)
		{
			Namespace = unicornAuxX11;

			var lowProtocol = Namespace.Definition.CreateNamespace("LowProtocol");
			lowProtocol.Define();
			LowProtocol = new PregeneratedLowProtocol(env, lowProtocol);

			Protocol = Namespace.Definition.CreateNamespace("Protocol");
			Protocol.Define();
			ProtocolRequest = Protocol.Definition.CreateClass("Request");
			ProtocolResponse = Protocol.Definition.CreateClass("Response");
			ProtocolReply = Protocol.Definition.CreateClass("Reply");
			ProtocolEvent = Protocol.Definition.CreateClass("Event");

			ProtocolAlternative =
				Protocol.Definition.CreateClassTemplate
				(
					"Alternative", ClassType.Class,
					new KeyValuePair<Identifier, ITemplateParameterType>("TClass", new TypenameType()),
					new KeyValuePair<Identifier, ITemplateParameterType>("TAltEnum", new TypenameType())
				);
		}
	}

	public class PregeneratedLowProtocol
	{
		public readonly Namespace Namespace;

		public readonly GlobalClass BlobReader;
		public readonly IMemberFunctionGroup BlobReaderRead;

		public readonly GlobalClass BlobWriter;
		public readonly IMemberFunctionGroup BlobWriterWrite;

		internal PregeneratedLowProtocol(Cpp.Environment env, Namespace lowProtocol)
		{
			Namespace = lowProtocol;

			BlobReader = Namespace.Definition.CreateClass("BlobReader");
			BlobReader.Define();
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Bool.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Char.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int8.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int16.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int32.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.Int64.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt8.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt16.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt32.MakeReferenceType()));
			BlobReader.Definition.CreateFunction("Read", env.Void, new KeyValuePair<Identifier, IType>("in", env.UInt64.MakeReferenceType()));
			BlobReaderRead = BlobReader.GetFunctionGroup("Read");

			BlobWriter = Namespace.Definition.CreateClass("BlobWriter");
			BlobWriter.Define();
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Bool));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Char));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int8));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int16));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int32));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.Int64));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt8));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt16));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt32));
			BlobWriter.Definition.CreateFunction("Write", env.Void, new KeyValuePair<Identifier, IType>("out", env.UInt64));
			BlobWriterWrite = BlobWriter.GetFunctionGroup("Write");
		}
	}
}
