#pragma once

#include <memory>
#include <vector>
#include "Layer.h"

namespace Phantom
{
	// Owns the layers. Regular layers come first, overlays are always on top.
	class LayerStack
	{
		public:
			LayerStack() = default;
			~LayerStack();

			LayerStack(const LayerStack&) = delete;
			LayerStack& operator=(const LayerStack&) = delete;

			Layer& PushLayer(std::unique_ptr<Layer> layer);
			Layer& PushOverlay(std::unique_ptr<Layer> overlay);
			void Clear();

			auto begin() { return _layers.begin(); }
			auto end() { return _layers.end(); }

		private:
			std::vector<std::unique_ptr<Layer>> _layers;
			std::size_t _insertIndex = 0;
	};
}
