#include <iostream>
#include "Renderer.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Sphere.h"
#include "Plane.h"

int main()
{
    // VAR
    constexpr int WIDTH = 1920;
    constexpr int HEIGHT = 1080;
    constexpr float ASPECT_RATIO = (float)WIDTH / HEIGHT;

    // INITIALIZATION
    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    Camera camera(90.0f, ASPECT_RATIO);
    //camera.SetView(glm::vec3, glm::vec3)
    Scene scene;
    //scene.SetSkyColor(glm::vec3, glm::vec3);

    // TEMP
    // create dielectric materials
    auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 2.0f }, 2.5f);
    auto coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);

    // create emissive materials
    auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);

    // add dielectric objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -3.0f, 0.0f, -6.0f }, 2.0f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, -1.0f }, 1.5f, coloredGlassMaterial));

    // add emissive objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -6.0f }, 1.5f, whiteLightMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -5.0f, 1.0f, -4.0f }, 1.0f, redLightMaterial));

    // add ground plane
    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -2.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    // MAIN LOOP
    scene.Render(framebuffer, camera, 50);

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
        if (quit) break;

        // RENDER
        //framebuffer.Clear();
        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}