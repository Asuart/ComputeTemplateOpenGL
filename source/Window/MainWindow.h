#pragma once
#include <string>
#include <optional>
#include <glm/glm.hpp>
#include <SDL2/SDL.h>

class WindowUI;

class MainWindow {
public:
    MainWindow(const std::string& name, glm::ivec2 resolution);
    virtual ~MainWindow();

    SDL_GLContext GetOpenGLContext() const;
    SDL_Window* GetSDLWindow() const;
    glm::ivec2 GetResolution() const;
    bool GetShouldClose() const;

    void Close();

    virtual void Start();

protected:
    SDL_GLContext m_glContext;
    SDL_Window* m_window = nullptr;
    WindowUI* m_ui;
    glm::ivec2 m_resolution = { 0, 0 };
	bool m_shouldClose = false;

    std::optional<SDL_Event> PollEvent() const;
	void HandleEvent(const SDL_Event& event);
	void SwapBuffers();

    virtual void Init();
    virtual void DrawFrame();
    virtual void Step();
};
