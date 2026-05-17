#include "MainWindow.h"

#include <iostream>

#include <glad/glad.h>

#include "WindowUI.h"
#include "DemoElement.h"

MainWindow::MainWindow(const std::string& name, glm::ivec2 resolution)
    : m_resolution(resolution) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_GAMECONTROLLER) != 0) {
        std::cout << "SDL2 initialization failed.\n";
        exit(1);
    }

    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    m_window = SDL_CreateWindow(name.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, m_resolution.x, m_resolution.y, SDL_WINDOW_OPENGL);
    if (!m_window) {
        std::cout << "SDL2 failed to create an OpenGL window.\n";
        exit(2);
    }

    m_glContext = SDL_GL_CreateContext(m_window);
    if (!m_glContext) {
        std::cout << "SDL2 failed to initialize OpenGL context.\n";
        exit(3);
    }
    SDL_GL_MakeCurrent(m_window, m_glContext);

    if (!gladLoadGL()) {
        std::cout << "GLAD initialization failed.\n";
        exit(4);
    }

    m_ui = new WindowUI(this, true);
}

MainWindow::~MainWindow() {
    SDL_GL_DeleteContext(m_glContext);
    SDL_DestroyWindow(m_window);
    SDL_Quit();
}

SDL_GLContext MainWindow::GetOpenGLContext() const {
    return m_glContext;
}

SDL_Window* MainWindow::GetSDLWindow() const {
    return m_window;
}

glm::ivec2 MainWindow::GetResolution() const {
    return m_resolution;
}

bool MainWindow::GetShouldClose() const {
    return m_shouldClose;
}

void MainWindow::Close() {
    m_shouldClose = true;
}

void MainWindow::Start() {
    Init();
    while(!m_shouldClose) {
        Step();
        DrawFrame();
        SwapBuffers();
        SDL_Event evnt;
        if (SDL_PollEvent(&evnt)) {
            HandleEvent(evnt);
        }
    }
}

std::optional<SDL_Event> MainWindow::PollEvent() const {
    SDL_Event evnt;
    if (SDL_PollEvent(&evnt)) {
        return evnt;
    }
    return {};
}

void MainWindow::HandleEvent(const SDL_Event& event) {
    if (event.type == SDL_QUIT) {
        Close();
    }
    if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID == SDL_GetWindowID(m_window)) {
    	Close();
    }
    m_ui->HandleEvent(event);
}

void MainWindow::SwapBuffers() {
    SDL_GL_SwapWindow(m_window);
}

void MainWindow::Init() {

}

void MainWindow::DrawFrame() {
    m_ui->Draw();
}

void MainWindow::Step() {

}
