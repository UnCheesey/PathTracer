#include "Scene.h"
#include "Framebuffer.h"
#include "Random.h"
#include "Camera.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples)
{
	numSamples = glm::max<size_t>(1, numSamples);

	for (int y = 0; y < framebuffer.GetHeight(); y++) 
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			glm::vec3 color{ 0.0f, 0.0f, 0.0f };
			for (size_t i = 0; i < numSamples; i++)
			{
				glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

				float u = (x + offset.x) / framebuffer.GetWidth();
				float v = 1 - ((y + offset.y) / framebuffer.GetHeight());
				glm::vec2 uv{ u, v };

				Ray ray = camera.GetRay(uv);

				color += Trace(ray, 5);
			}

			color /= (float)numSamples;

			framebuffer.SetPixel(x, y, color);
		}
	}
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::Trace(const Ray& ray, size_t depth)
{
	if (depth == 0) return { 0.0f, 0.0f, 0.0f };

	HitRecord record;
	bool hit = false;
	float closest = std::numeric_limits<float>::infinity();

	for (auto& object : m_objects)
	{
		if (object->Hit(ray, 0.01f, closest, record))
		{
			closest = record.t;
			hit = true;
		}
	}

	if (hit)
	{
		glm::vec3 attenuation;
		Ray scattered;

		if (record.material->Scatter(ray, record, attenuation, scattered))
			return attenuation * Trace(scattered, depth - 1);

		return record.material->GetEmission();
	}


	return GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 direction = glm::normalize(ray.direction);

	float t = (direction.y + 1.0f) * 0.5f;

	glm::vec3 white{ 1.0f, 1.0f, 1.0f };
	glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

	return glm::mix(white, blue, t);
}