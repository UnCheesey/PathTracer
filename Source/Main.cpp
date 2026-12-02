#include <iostream>
#include "Renderer.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include "Ray.h"

glm::vec3 RayColor(const Ray& ray) {
    glm::vec3 direction = glm::normalize(ray.direction);

    float t = (direction.y + 1.0f) * 0.5f;

    glm::vec3 white{ 1.0f, 1.0f, 1.0f };
    glm::vec3 blue{ 0.5f, 0.7f, 1.0f };

    return glm::mix(white, blue, t);
};

int main()
{
    constexpr int WIDTH = 1920;
    constexpr int HEIGHT = 1080;
    float aspect_ratio = (float)WIDTH / HEIGHT;

    Camera camera = Camera(aspect_ratio);

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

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
        framebuffer.Clear();

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                float u = (x + 0.5f) / WIDTH;
                float v = 1 - ((y + 0.5f) / HEIGHT);
                glm::vec2 uv{ u, v };

                Ray ray = camera.GetRay(uv);

                glm::vec3 color = RayColor(ray);

                framebuffer.SetPixel(x, y, color);
            }
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}