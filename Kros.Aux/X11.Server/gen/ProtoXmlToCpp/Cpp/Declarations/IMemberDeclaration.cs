using System;
namespace Unicorn.InternalTools.Aux.X11.ProtoXmlToCpp.Cpp
{
	public interface IMemberDeclaration :
		IDeclaration, IScoped<IClassDeclaration>
	{
		new IClassDeclaration Parent { get; }
		Accessibility Accessibility { get; }
	}
}
