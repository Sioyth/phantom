#pragma once

#include <string>
#include <utility>

namespace Phantom
{
	// A Layer is a slice of per-frame behaviour that the Application drives.
	// The editor, a game, debug overlays, etc. are all layers.
	class Layer
	{
		public:
			explicit Layer(std::string name = "Layer") : _name(std::move(name)) {}
			virtual ~Layer() = default;

			Layer(const Layer&) = delete;
			Layer& operator=(const Layer&) = delete;

			virtual void OnAttach() {}
			virtual void OnDetach() {}
			virtual void OnUpdate(float /*dt*/) {}
			virtual void OnImGuiRender() {}

			const std::string& Name() const { return _name; }

		private:
			std::string _name;
	};
}
