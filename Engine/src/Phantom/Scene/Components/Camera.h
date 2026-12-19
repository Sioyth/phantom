#pragma once
#include <glm/glm.hpp>
#include "Transform.h"

namespace Phantom
{

	enum class CameraProjection
	{
		Perspective = 0, Ortographic
	};

	struct Camera
	{
	public:
		Camera();
		const glm::mat4& proj() const { return _proj; }
		const glm::mat4& view() const { return _view; }

		void CalculateMatrices(const Transform& transform, float aspectRatio);

	private:
		float _fov;
		glm::mat4 _proj;
		glm::mat4 _view;
		glm::vec2 _clippingPlanes; // near fars
		CameraProjection _projection;


	};
}

