#pragma once
#include <glm/glm.hpp>
#include <string>
#include "Phantom/Renderer/Material.h"
#include "Phantom/Renderer/Model.h"

namespace Phantom
{
	enum class LightType
	{
		Directional, Point, Spot, Area
	};


	struct MeshRenderer
	{
		Phantom::Model _model;
		Phantom::Material _material;

		explicit MeshRenderer(const Phantom::Model& model) : _model(model) {}
	};

	struct Light
	{
		float _intensity = 1.0f;
		glm::vec3 _color { 1.0f };
		LightType _type = LightType::Point;

		// Single constructor with defaults (a separate `Light() = default` made
		// default construction ambiguous).
		explicit Light(const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f, LightType type = LightType::Point)
			: _intensity(intensity), _color(color), _type(type) {}
	};

	struct Tag
	{
		//Model;
		std::string _name;
		Tag() = default;
		explicit Tag(const std::string& name) : _name(name) {}
	};
}