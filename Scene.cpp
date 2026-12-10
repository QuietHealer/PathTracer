#include "Scene.h"
#include "Object.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Random.h"
#include "Material.h"
#include <iostream>

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, size_t depth)
{
	numSamples = glm::max<size_t>(1, numSamples);

	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			glm::vec3 color{ 0.0f,0.0f,0.0f };
			for (size_t i = 0; i < numSamples; i++)
			{
				glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

				float u = (x + offset.x) / framebuffer.GetWidth();
				float v = 1 - ((y + offset.y) / framebuffer.GetHeight());
				glm::vec2 uv{ u,v };

				Ray ray = camera.GetRay(uv);

				color += Trace(ray, 5);
			}

			color /= (float)numSamples;

			framebuffer.SetPixel(x, y, color);
		}

		std::cout << "y: "<< y << std::endl;
	}
}
glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
	if (depth == 0) return { 0.0f,0.0f,0.0f };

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
		Ray scatter;
		if (record.material->Scatter(ray, record, attenuation, scatter))
			return attenuation * Trace(scatter, depth - 1);

		return record.material->GetEmission();
	}

	return GetSkyColor(ray);
}
glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	{
		// normalize ray direction
		glm::vec3 direction = glm::normalize(ray.direction);

		// remap the y direction from [-1, 1] to [0, 1]
		// downward rays have smaller t values, while upward rays have larger t values
		float t = (direction.y + 1.0f) * 0.5f;

		// define the bottom and top colors of the sky gradient

		// linearly interpolate between white and blue using t.
		return glm::mix(m_skyBottom, m_skyTop, t);
	}
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}



