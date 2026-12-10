#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
	Ray ray;

	ray.origin = m_eye;
	glm::vec3 destination = m_lowerLeft + (m_horizontal * uv.x) + (m_vertical * uv.y);
	ray.direction = destination - m_eye;

	return ray;
}

void Camera::SetView(const glm::vec3& eye, const glm::vec3& target, const glm::vec3& up)
{
	m_eye = up;
	m_forward = glm::normalize(target - eye);
	m_right = glm::normalize(glm::cross(m_forward, up));
	m_up = glm::normalize(glm::cross(m_right, m_forward));

	CalculateViewPort();
}

void Camera::CalculateViewPort()
{
	float theta = glm::radians(m_fov);

	float viewPortHeight = 2.0f * glm::tan(theta * 0.5f);
	float viewPortWidth = viewPortHeight * m_aspectRatio;

	m_horizontal = m_right * viewPortWidth;
	m_vertical = m_up * viewPortHeight;

	m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}
