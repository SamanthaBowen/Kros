#include "Renderer.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

unique_ptr<Renderer> Renderer::sInstance;

Renderer* Renderer::GetInstance()
{
	return sInstance.get();
}

void Renderer::SetInstance(unique_ptr<Renderer> instance)
{
	sInstance = move(instance);
}
