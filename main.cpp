// Draw a window in CPP how?
#include <random>
#include <stdio.h>
#include <vector>
#define GLFW_INCLUDE_NONE // This is to ensure header conflicts not happening.
#include <GLFW/glfw3.h>
#include <glad/gl.h>

// Draw a grid so that i can use to draw the square
int WIDTH = 1600;
int HEIGHT = 1600;
int PIXEL_SIZE = 8;

void init_game_state(std::vector<std::vector<bool>> &game_state) {
    for (int i = 0; i < WIDTH / PIXEL_SIZE; i++) {
        for (int j = 0; j < HEIGHT / PIXEL_SIZE; j++) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::bernoulli_distribution dist(0.4);
            bool cell_state = dist(gen);
            game_state[i][j] = cell_state;
        }
    }
}
bool is_alive(std::vector<std::vector<bool>> &grid, int x, int y) {
    int width = grid.size();
    int height = grid[0].size();
    if (x < 0 || x >= width || y < 0 || y >= height)
        return false;
    return grid[x][y];
}

void state_step(std::vector<std::vector<bool>> &game_state) {
    std::vector<std::vector<bool>> next_state(WIDTH / PIXEL_SIZE,
                                              std::vector<bool>(HEIGHT / PIXEL_SIZE, false));

    for (int i = 0; i < WIDTH / PIXEL_SIZE; i++) {
        for (int j = 0; j < HEIGHT / PIXEL_SIZE; j++) {
            // Check the neighbors
            int cur_x = i;
            int cur_y = j;
            int count_alive_neighbors = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    if (is_alive(game_state, cur_x + dx, cur_y + dy)) {
                        count_alive_neighbors++;
                    }
                }
            }
            bool cur_state = game_state[i][j];
            if (cur_state) {
                if (count_alive_neighbors < 2 || count_alive_neighbors > 3) {
                    cur_state = false;
                }
                next_state[i][j] = cur_state;
            } else {
                if (count_alive_neighbors == 3) {
                    cur_state = true;
                }
                next_state[i][j] = cur_state;
            }
        }
    }
    game_state = next_state;
}

void error_callback(int error, const char *description) {
    fprintf(stderr, "Error: %s\n", description);
}

static void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}
void draw_rectangle(GLint x, GLint y, GLint width, GLint height) {
    glScissor(x, y, width, height);
    glClear(GL_COLOR_BUFFER_BIT);
}
// init this to all false value
std::vector<std::vector<bool>> CONWAY_STATE(WIDTH / PIXEL_SIZE,
                                            std::vector<bool>(HEIGHT / PIXEL_SIZE, false));

int main() {
    glfwSetErrorCallback(error_callback);

    if (!glfwInit()) {
        // Error handle here
    }
    // Nearly most events are sent through callbacks by GLFW. Callbacks are C functions that are
    // called by GLFW describing the event. If a glfw funciton failed en error is reported to
    // the GLFW error call back. We need an error callback function with a template so that glfw
    // will use that callback funciton whenever an error happen

    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Conway", NULL, NULL);

    if (!window) {
        // do something here
        // need to know what is the best error handling practice here in cpp
    }

    // OpenGL usage need something call a context of that window which i don't get
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // V-sync to reduce game speed and match monitor refresh rate
    glfwSetKeyCallback(window, key_callback);
    // The context will be linked with the window screen
    // to access better openGL api we need to use a loader whcih need to be intialize with a
    // context
    gladLoadGL(glfwGetProcAddress);
    // Termination
    // Init the viewPort for openGL to draw in
    // glfwGetFramebufferSize(window, &WIDTH, &HEIGHT);
    glViewport(0, 0, WIDTH, HEIGHT);

    double STEP_SECONDS = 0.01;
    double last_update = glfwGetTime();

    init_game_state(CONWAY_STATE);
    while (!glfwWindowShouldClose(window)) {
        // This is only to reset the boundary of the scissor to the size of the window so that
        // we can reset the canvas
        double now = glfwGetTime();
        if (now - last_update >= STEP_SECONDS) {
            state_step(CONWAY_STATE);
            last_update = now;
        }

        glDisable(GL_SCISSOR_TEST);
        // clear everything to background color by default the siccor size is the window
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glEnable(GL_SCISSOR_TEST);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        // Draw things here
        for (size_t i = 0; i < CONWAY_STATE.size(); ++i) {
            for (size_t j = 0; j < CONWAY_STATE[i].size(); ++j) {
                if (CONWAY_STATE[i][j]) {
                    draw_rectangle(i * PIXEL_SIZE, j * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE);
                }
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
        // sleep or something here to slow thigns down
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
