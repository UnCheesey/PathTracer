#include "Scene.h"
#include "Framebuffer.h"
#include "Camera.h"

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
			
			HitRecord record;
			bool hit = false;
			float closest = 1000.0f;
			for (auto& object : m_objects)
			{
				if (object->Hit(ray, 0, closest, record))
				{
					closest = record.t;
					hit = true;
				}
			}

			glm::vec3 color = (hit) ? record.color : GetSkyColor(ray);

			framebuffer.SetPixel(x, y, color);
		}
	}
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 direction = glm::normalize(ray.direction);

	float t = (direction.y + 1.0f) * 0.5f;

	glm::vec3 white{ 1.0f, 1.0f, 1.0f };
	glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

	return glm::mix(white, blue, t);
}