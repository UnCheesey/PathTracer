#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"

glm::vec3 RayColor(const Ray& ray) {
	glm::vec3 direction = glm::normalize(ray.direction);

	float t = (direction.y + 1.0f) * 0.5f;

	glm::vec3 white{ 1.0f, 1.0f, 1.0f };
	glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

	return glm::mix(white, blue, t);
};

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
	for (int y = 0; y < framebuffer.GetHeight(); y++) 
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			float u = (x + 0.5f) / framebuffer.GetWidth();
			float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
			glm::vec2 uv{ u, v };

			Ray ray = camera.GetRay(uv);

			glm::vec3 color = RayColor(ray);

			framebuffer.SetPixel(x, y, color);
		}
	}
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	return glm::vec3();
}