using System;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class ListTranslation :
		IDataMemberTranslation<X11.List>
	{
		private IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> mStructoid;
		private Cpp.IDeclaredMemberVariable mCppMember;

		public ProtocolTranslation Protocol
		{
			get
			{
				return mStructoid.Protocol;
			}
		}

		public X11.List X11Member { get; private set; }

		X11.Member IDataMemberTranslation.X11Member => X11Member;

		public ListTranslation(IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> structoid, X11.List x11)
		{
			mStructoid = structoid;
			X11Member = x11;

			GenerateCppMember();
		}

		private void GenerateCppMember()
		{
			Cpp.Identifier identifier = mStructoid.Protocol.GetCppPrivateFieldId(X11Member.Name);
			Cpp.IType type;
			int count;

			if ((X11Member.Count != null) && (X11Member.Count.TryEvaluate(out count)))
				type = Protocol.ToCpp(X11Member.ElementType).MakeArrayType(count);
			else
			{
				var elementType = X11Member.ElementType;

				if (elementType == Protocol.X11.TypesByName["char"])
					type = Protocol.CppEnvironment.StdString;
				else if (elementType == Protocol.X11.TypesByName["CHAR2B"])
					type = Protocol.CppEnvironment.StdU16String;
				else
					type = Protocol.CppEnvironment.StdVector.MakeInstance(Protocol.ToCpp(elementType));
			}

			mCppMember = mStructoid.CppType.Definition.CreateVariable(identifier, type);
		}

		public void AppendReadStatements(Body body, Expression server, Expression blobReader, Expression inStructRef)
		{
			if (mCppMember.Type is ArrayType)
			{
				var cppMemberTypeAt = (ArrayType)mCppMember.Type;

				// TODO: Implement
			}
			else
			{
				// TODO: Implement.
			}

			// TODO: For Loop

			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Body body, Expression server, Expression blobWriter, Expression outStructValue)
		{
			// TODO: For Loop

			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
