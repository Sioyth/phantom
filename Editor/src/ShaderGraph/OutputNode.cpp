#include "OutputNode.h"

#include <fstream>
#include <sstream>

#include <Phantom/Core/Base.h>
#include <Phantom/Core/Paths.h>

namespace Phantom::Editor
{
	namespace
	{
		constexpr const char* kFragmentPrelude =
			"#version 460 core\n"
			"struct v2f\n"
			"{\n"
			"	vec4 _position;\n"
			"	vec3 _normal;\n"
			"	vec2 _uvs;\n"
			"};\n"
			"in v2f _v2f;\n"
			"out vec4 fragColor;\n"
			"uniform float _time;\n"
			"void main()\n"
			"{\n";
	}

	OutputNode::OutputNode(std::unique_ptr<Shader>& target)
		: _target(target)
	{
		_constant = true;
		_name = "Fragment";
		AddSlot("Albedo", SlotType::Input, DataType::Vec3);
	}

	void OutputNode::Resolve()
	{
		Node::Resolve();

		// Only read the input as a vec3 if that's what it actually holds.
		glm::vec3 albedo(1.0f);
		const UniformValue* input = _inputSlots[0]._data;
		if (input && input->GetDataType() == DataType::Vec3 && input->GetDataAddress())
			albedo = *CastTo<glm::vec3>(input->GetDataAddress());

		std::ostringstream fragment;
		fragment << kFragmentPrelude
			<< "	fragColor = vec4(" << albedo.x << ", " << albedo.y << ", " << albedo.z << ", 1.0);\n"
			<< "}\n";
		const std::string fragmentSource = fragment.str();

		// Keep a copy on disk for inspection (previously this was only
		// written when the file already existed, so the first compile used an
		// empty shader).
		if (std::ofstream file("shadergraph.frag"); file)
			file << fragmentSource;

		const auto vertexSource = Shader::ReadFile(Paths::EngineAsset("shaders/default.vert"));
		if (!vertexSource)
			return;

		if (!_target)
			_target = std::make_unique<Shader>();
		if (!_target->Compile(*vertexSource, fragmentSource))
			PH_LOG_ERROR("Shader graph failed to compile");
	}
}
