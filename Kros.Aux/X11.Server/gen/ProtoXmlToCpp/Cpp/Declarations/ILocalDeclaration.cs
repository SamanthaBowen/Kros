using System;
namespace Kros.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface ILocalDeclaration :
		IDeclaration, IScoped<LocalScopeStatement>
	{
		new LocalScopeStatement Parent { get; }
	}
}
