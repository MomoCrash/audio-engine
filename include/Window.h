#pragma once

#include <GLFW/glfw3.h>

enum class CursorState {
    NORMAL 		= 0x00034001,
    HIDDEN 		= 0x00034002,
    DISABLED	= 0x00034003,
};

enum class InputMode {
    CURSOR					= 0x00033001,
    STICKY_KEYS				= 0x00033002,
    STICKY_MOUSE_BUTTONS	= 0x00033003,
    LOCK_KEY_MODS			= 0x00033004,
    RAW_MOUSE_MOTION		= 0x00033005,
};

class Window {

public:
    Window(const char* title, const int32 width, const int32 height);
    virtual ~Window();

    GLFWwindow* GetWindow();
    bool IsOpen() const { return !glfwWindowShouldClose(m_window); }

protected:

    GLFWwindow* m_window;
    const char* m_title;
    const int32 m_width;
    const int32 m_height;
};