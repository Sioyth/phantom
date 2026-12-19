#include <Phantom.h>
#include <Phantom/Core/EntryPoint.h>

#include "EditorLayer.h"

namespace Phantom::Editor
{
	// The editor is just another Phantom application: the engine owns the
	// window and the main loop, the editor contributes its layer.
	class EditorApplication final : public Application
	{
		public:
			explicit EditorApplication(const ApplicationSpecification& spec)
				: Application(spec)
			{
				PushLayer<EditorLayer>();
			}
	};
}

std::unique_ptr<Phantom::Application> Phantom::CreateApplication(ApplicationCommandLineArgs args)
{
	ApplicationSpecification spec;
	spec.Name = "Phantom Editor";
	spec.Width = 1600;
	spec.Height = 900;
	spec.CommandLineArgs = args;
	return std::make_unique<Editor::EditorApplication>(spec);
}
