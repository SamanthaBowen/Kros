using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp
{
	public class Generator
	{
		private Translations.ProtocolTranslation mTranslation;

		public Generator(X11.Protocol protocol)
		{
			mTranslation = new Translations.ProtocolTranslation(protocol);
		}

		public string GenerateHpp(X11.IType x11)
		{
			var cpp = mTranslation.ToCpp(x11);

			if (cpp is Cpp.IGlobalDeclaration)
				return GenerateHpp((Cpp.IGlobalDeclaration)cpp);
			else
				throw new NotSupportedException();
		}

		public string GenerateCpp(X11.IType x11)
		{
			var cpp = mTranslation.ToCpp(x11);

			if (cpp is Cpp.IGlobalDeclaration)
				return GenerateCpp((Cpp.IGlobalDeclaration)cpp);
			else
				throw new NotSupportedException();
		}

		public string GenerateMajorOpcodeHpp()
		{
			return GenerateHpp(mTranslation.CppMajorOpcode, mTranslation.CppMajorOpcodeToString);
		}

		public string GenerateMajorOpcodeCpp()
		{
			return GenerateCpp(mTranslation.CppMajorOpcodeToString);
		}

		public string GenerateResponseTypeHpp()
		{
			return GenerateHpp(mTranslation.CppResponseType, mTranslation.CppResponseTypeToString);
		}

		private string GenerateHpp(Cpp.IGlobalDeclaration primaryCpp, params Cpp.IGlobalDeclaration[] secondaryCpps)
		{
			return new Generators.HeaderFileGenerator(primaryCpp, secondaryCpps).ToString();
		}

		private string GenerateCpp(params Cpp.IGlobalDeclaration[] cpps)
		{
			var generator = new Generators.ImplementationFileGenerator(mTranslation.CppEnvironment);

			foreach (var cpp in cpps)
				generator.AddDefined(cpp, true);

			return generator.ToString();
		}
	}
}
