#include "LayerStack.h"

namespace Phantom
{
	LayerStack::~LayerStack()
	{
		Clear();
	}

	Layer& LayerStack::PushLayer(std::unique_ptr<Layer> layer)
	{
		Layer& ref = *layer;
		_layers.insert(_layers.begin() + static_cast<std::ptrdiff_t>(_insertIndex), std::move(layer));
		_insertIndex++;
		ref.OnAttach();
		return ref;
	}

	Layer& LayerStack::PushOverlay(std::unique_ptr<Layer> overlay)
	{
		Layer& ref = *overlay;
		_layers.push_back(std::move(overlay));
		ref.OnAttach();
		return ref;
	}

	void LayerStack::Clear()
	{
		// Detach in reverse order so later layers can still rely on earlier ones.
		for (auto it = _layers.rbegin(); it != _layers.rend(); ++it)
			(*it)->OnDetach();
		_layers.clear();
		_insertIndex = 0;
	}
}
