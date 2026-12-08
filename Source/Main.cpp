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
    Camera camera(ASPECT_RATIO);
    Scene scene;

    // TEMP
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0, 0, -5 }, 1.0f, glm::vec3{ 1, 0, 0 }));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1, 0, -3 }, 0.5f, glm::vec3{ 0, 0, 1 }));
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 2, 0, -6 }, 1.0f, glm::vec3{ 0, 1, 0 }));
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0, -1, 0 }, glm::vec3{ 0, 1, 0 }, glm::vec3{ 0, 1, 1 }));

    // MAIN LOOP
    scene.Render(framebuffer, camera, 1);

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