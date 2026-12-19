#pragma once

#include <memory>
#include <Phantom/Renderer/Shader.h>

#include "ShaderGraph/Graph.h"

namespace Phantom::Editor
{
	class OutputNode;

	class ShaderGraphPanel
	{
		public:
			void Render();
			void Shutdown() { _compiledShader.reset(); }

			// The shader produced by the graph, or nullptr until it first compiles.
			Shader* CompiledShader() const { return _compiledShader && _compiledShader->IsValid() ? _compiledShader.get() : nullptr; }

		private:
			void ContextMenu();

			GraphContext _graphContext;
			std::unique_ptr<Shader> _compiledShader;
			OutputNode* _outputNode = nullptr;
			bool _initialised = false;
	};
}
