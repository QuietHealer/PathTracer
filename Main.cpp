#include <iostream>

#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"
#include "Random.h"

#include <cstdlib>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>


int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(70.0f, ASPECT_RATIO);
    camera.SetView(glm::vec3{ -2,1,7 }, glm::vec3{ 0,0,0 });
    Scene scene;

    //scene.SetSkyColor(glm::vec3{ 0.8f,0.3f,0.3f }, glm::vec3{ 1.0f,1.0f,1.0f });

    std::shared_ptr<Material> red_materil = std::make_unique<Lambertian>(glm::vec3{ 1,0,0 });
    std::shared_ptr<Material> green_materil = std::make_unique<Lambertian>(glm::vec3{ 0,1,0 });
    std::shared_ptr<Material> blue_materil = std::make_unique<Lambertian>(glm::vec3{ 0,0,1 });
    std::shared_ptr<Material> metal_materil = std::make_shared<Metal>(glm::vec3{ 1,1,1 },0.2f);
    std::shared_ptr<Material> white_materil = std::make_shared<Lambertian>(glm::vec3{ 1,1,1 });
    std::shared_ptr<Material> glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    std::shared_ptr<Material> coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);
    std::shared_ptr<Material> whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    std::shared_ptr<Material> redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);
    std::shared_ptr<Material> groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0,0,-5 }, 1.0f,metal_materil));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2,0,-7 }, 2.0f,red_materil));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2,0,-3 }, 1.0f,blue_materil));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -3.0f }, 2.0f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, 2.0f }, 1.5f, coloredGlassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -3.0f }, 1.5f, whiteLightMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 3.0f, 1.0f, -1.0f }, 1.0f, redLightMaterial));
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    std::shared_ptr<Material> materials[] = { red_materil, blue_materil, green_materil, glassMaterial, whiteLightMaterial};

    for (size_t i = 0; i < 10; i++)
    {
        scene.AddObject(std::make_unique<Sphere>(glm::vec3{ Random::GetFloat(-5,5),Random::GetFloat(-5,5),Random::GetFloat(-5,5) }, Random::GetFloat(0.2f, 2.0f), materials[rand()% 5]));

    }


    scene.Render(framebuffer, camera, 50 ,5);

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        //framebuffer.Clear();

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}