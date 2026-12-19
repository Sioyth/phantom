#pragma once

#include <memory>
#include <Phantom/Renderer/Shader.h>

#include "Node.h"

namespace Phantom::Editor
{
	// Terminal node of the shader graph: turns its inputs into GLSL and
	// compiles it into the shader owned by the ShaderGraphPanel.
	class OutputNode : public Node
	{
		public:
			explicit OutputNode(std::unique_ptr<Shader>& target);
			void Resolve() override;

		private:
			std::unique_ptr<Shader>& _target;
	};
}
