using System;
namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IGlobalDeclaration :
		IDeclaration, IScoped<Namespace>
	{
		new Namespace Parent { get; }
	}
}
