#include "ShaderGraphPanel.h"

#include <imgui/imgui.h>
#include <Phantom/Core/Time.h>

#include "ShaderGraph/OutputNode.h"

namespace Phantom::Editor
{
	namespace
	{
		// Out = A * B, where A is a vec3 (or 1) and B a float (or 1).
		class MultiplyNode : public Node
		{
			public:
				MultiplyNode()
				{
					_name = "Multiply";
					AddSlot("A", SlotType::Input);
					AddSlot("B", SlotType::Input);
					AddSlot("Out", SlotType::Output, DataType::Vec3);
				}

				void Resolve() override
				{
					Node::Resolve();

					glm::vec3 a(1.0f);
					float b = 1.0f;
					if (const UniformValue* in = _inputSlots[0]._data; in && in->GetDataAddress())
					{
						if (in->GetDataType() == DataType::Vec3) a = *CastTo<glm::vec3>(in->GetDataAddress());
						else if (in->GetDataType() == DataType::Float) a = glm::vec3(*CastTo<float>(in->GetDataAddress()));
					}
					if (const UniformValue* in = _inputSlots[1]._data; in && in->GetDataAddress())
					{
						if (in->GetDataType() == DataType::Float) b = *CastTo<float>(in->GetDataAddress());
						else if (in->GetDataType() == DataType::Double) b = static_cast<float>(*CastTo<double>(in->GetDataAddress()));
					}

					*CastTo<glm::vec3>(_outputSlots[0]._data->GetDataAddress()) = a * b;
				}
		};
	}

	void ShaderGraphPanel::Render()
	{
		_graphContext.BeginGraph("ShaderGraph");
		if (!_initialised)
		{
			_initialised = true;
			_outputNode = new OutputNode(_compiledShader);
			_graphContext.CreateNode(_outputNode, ImVec2(250, 250));
			_graphContext.CreateVariable("Time", Time::DeltaTimePtr(), true, DataType::Double);
		}

		ContextMenu();
		_graphContext.EndGraph();
	}

	void ShaderGraphPanel::ContextMenu()
	{
		static Node* nodeHovered = nullptr;
		if (ImGui::IsWindowHovered() && !ImGui::IsAnyItemActive() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
		{
			ImGui::OpenPopup("Menu");
			nodeHovered = _graphContext.GetGraph()->_nodeHovered;
		}

		if (ImGui::BeginPopup("Menu"))
		{
			if (nodeHovered)
			{
				// The output node owns the link to the compiled shader: keep it.
				if (nodeHovered != _outputNode && ImGui::MenuItem("Delete"))
				{
					_graphContext.DeleteNode(nodeHovered);
					nodeHovered = nullptr;
				}
			}
			else
			{
				const ImVec2 pos = _graphContext.GetGraphPosition();
				if (ImGui::MenuItem("Create multiply node"))
					_graphContext.CreateNode(new MultiplyNode(), pos);
			}
			ImGui::EndPopup();
		}
	}
}
