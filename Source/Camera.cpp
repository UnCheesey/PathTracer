#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
	Ray ray;

	ray.origin = m_eye;
	glm::vec3 destination = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y);
	ray.direction = destination - m_eye;

	return ray;
}

void Camera::CalculateViewPort()
{
	float viewPortHeight = 2.0f;
	float viewPortWidth = viewPortHeight * m_aspectRatio;

	m_horizontal = m_right * viewPortWidth;
	m_vertical = m_up * viewPortHeight;

	m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}
