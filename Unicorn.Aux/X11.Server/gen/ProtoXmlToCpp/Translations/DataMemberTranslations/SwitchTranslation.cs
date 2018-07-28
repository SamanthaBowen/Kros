using System;
using System.Collections.Generic;

using Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Translations
{
	public class SwitchTranslation :
		IDataMemberTranslation<X11.Switch>
	{
		private IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> mStructoid;
		private List<IDataMemberTranslation> mMembers = new List<IDataMemberTranslation>();

		public ProtocolTranslation Protocol
		{
			get
			{
				return mStructoid.Protocol;
			}
		}

		public X11.Switch X11Member { get; private set; }

		X11.Member IDataMemberTranslation.X11Member => X11Member;

		public SwitchTranslation(IDataTypeTranslation<X11.IStructoid, Cpp.IDeclaredClass> structoid, X11.Switch x11)
		{
			mStructoid = structoid;
			X11Member = x11;

			GenerateCppMembers();
		}

		private void GenerateCppMembers()
		{
			foreach (var bitCase in X11Member.Cases)
			{
				IDataMemberTranslation member;

				if (bitCase.Member is X11.Field)
					member = new FieldTranslation(mStructoid, (X11.Field)bitCase.Member, true);
				else if (bitCase.Member is X11.Switch)
					throw new NotSupportedException("Can't have Switch within Switch.");
				else
					throw new NotImplementedException();

				mMembers.Add(member);
			}
		}

		public void AppendReadStatements(Body body, Expression server, Expression blobReader, Expression inStructRef)
		{
			// TODO: Implement.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}

		public void AppendWriteStatements(Body body, Expression server, Expression blobWriter, Expression outStructValue)
		{
			// TODO: Implement.
			body.AddThrow(Protocol.CppEnvironment.StdLogicError.Construct());
		}
	}
}
