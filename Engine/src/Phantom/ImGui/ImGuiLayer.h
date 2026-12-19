#pragma once

#include "Phantom/Core/Window.h"

namespace Phantom
{
	// Owns the Dear ImGui context and backends. The Application wraps every
	// layer's OnImGuiRender() between Begin() and End().
	class ImGuiLayer
	{
		public:
			explicit ImGuiLayer(Window& window);
			~ImGuiLayer();

			ImGuiLayer(const ImGuiLayer&) = delete;
			ImGuiLayer& operator=(const ImGuiLayer&) = delete;

			void Begin();
			void End();

		private:
			static void SetDefaultTheme();
	};
}
