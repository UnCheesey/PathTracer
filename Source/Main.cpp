#include <iostream>
#include "Renderer.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Ray.h"



int main()
{
    constexpr int WIDTH = 1920;
    constexpr int HEIGHT = 1080;
    float aspect_ratio = (float)WIDTH / HEIGHT;

    Camera camera;
    Renderer renderer;
    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }
    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Scene scene;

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

        // Clear the framebuffer to black.
        framebuffer.Clear();

        scene.Render(framebuffer, camera);

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}