#pragma once

#include <glm/glm.hpp>
#include "Ray.h"

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) : m_aspectRatio(aspectRatio) { CalculateViewPort(); }
	
	Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewPort();

private:
	float m_aspectRatio{ 1.0f };

	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
	glm::vec3 m_lowerLeft{ 0 };

	glm::vec3 m_eye{ 0, 0, 0 };
	glm::vec3 m_forward{ 0, 0, -1 };
	glm::vec3 m_up{ 0, 1, 0};
	glm::vec3 m_right{ 1, 0 ,0 };

};