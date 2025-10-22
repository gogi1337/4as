#define RGFW_IMPLEMENTATION
#define RGFW_OPENGL
#include "RGFW.h"

#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#ifdef RGFW_MACOS
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif

typedef struct {
    time_t current_time;
    struct tm* time_info;
    float second_angle;
    float minute_angle;
    float hour_angle;
} State;

typedef enum {
    MODE_CLOCK = 0,
    MODE_INCREMENT,
    MODE_DECREMENT,
} Mode;

int main(int argc, char** argv) {
    RGFW_window* win = RGFW_createWindow("4as", 0, 0, 800, 600, RGFW_windowCenter | RGFW_windowNoResize | RGFW_windowOpenGL);
    State state = {0};

    while (RGFW_window_shouldClose(win) == RGFW_FALSE) {
        RGFW_event event;
        while (RGFW_window_checkEvent(win, &event)) {
            if (event.type == RGFW_quit) break;
        }

        glClearColor(0.191919f, 0.191919f, 0.191919f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        time(&state.current_time);
        state.time_info = localtime(&state.current_time);

        state.second_angle = state.time_info->tm_sec * 6.0f;
        state.minute_angle = (state.time_info->tm_min + state.time_info->tm_sec/60.0f) * 6.0f;
        state.hour_angle = ((state.time_info->tm_hour % 12) + state.time_info->tm_min/60.0f) * 30.0f;

        // Draw clock circle
        glBegin(GL_LINE_LOOP);
        for(int i = 0; i < 60; i++) {
            float angle = i * 6.0f * (3.14f/180.0f);
            glVertex2f(0.5f * cos(angle), 0.5f * sin(angle));
        }
        glEnd();

        // Draw hour hand (rotate and draw line)
        glPushMatrix();
        glRotatef(-state.hour_angle + 90, 0, 0, 1);
        glBegin(GL_LINES);
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2f(0, 0);
        glVertex2f(0.3f, 0);
        glEnd();
        glPopMatrix();
        
        RGFW_window_swapBuffers_OpenGL(win);
        glFlush();
    }

    RGFW_window_close(win);
    return 0;
}