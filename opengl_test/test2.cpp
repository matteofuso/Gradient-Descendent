#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <cmath>

double eval(double x, double y)
{
    return std::sin(x) - std::cos(y);
}

struct Domain
{
    double x1, x2;
    double y1, y2;
};

struct CameraState
{
    double rotX;
    double rotZ;
    double zoom;
    double lastX;
    double lastY;
    bool dragging;
};

Domain d{-2, 2, -2, 2};
const double max = std::max({d.x1, d.x2, d.y1, d.y2});
CameraState camera{-70, -135, max * 1.1, 0, 0, false};

void mouseCallBack(GLFWwindow* window, double xoffset, double yoffset)
{
    if (yoffset > 0 && camera.zoom > max * 0.1) {
        camera.zoom -= max / 20;
    } else if (yoffset < 0 && camera.zoom < max * 10) {
        camera.zoom += max / 20;
    }
}

void mouseButtonCallBack(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            camera.dragging = true;
            glfwGetCursorPos(window, &camera.lastX, &camera.lastY);
        } else if (action == GLFW_RELEASE) {
            camera.dragging = false;
        }
    }
}

void cursorPosCallBack(GLFWwindow* window, double xpos, double ypos)
{
    if (!camera.dragging) return;

    double dx = xpos - camera.lastX;
    double dy = ypos - camera.lastY;
    camera.lastX = xpos;
    camera.lastY = ypos;

    const double sensitivity = 0.4;
    camera.rotZ += dx * sensitivity; // sinistra/destra ruota attorno a Z
    camera.rotX += dy * sensitivity; // su/giù inclina attorno a X
}

int main(int argc, char **argv)
{
    int width = 0;
    int height = 0;
    int triangles = 100;
    // Logging degli errori
    glfwSetErrorCallback([](int, const char *message)
                         { std::cerr << "GLFW: " << message << '\n'; });

    // Inizializzazione GLFW
    if (glfwInit() == GLFW_FALSE)
    {
        return 1;
    }

    // Versione suggerita 2.1
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    // Gestione frammenti sovrapposti
    glfwWindowHint(GLFW_DEPTH_BITS, 24);

    // Creazione finestra
    GLFWwindow *window = glfwCreateWindow(1000, 600, "Prova OpenGL", nullptr, nullptr); // Creo Finestra
    if (!window)
    {
        glfwTerminate();
        std::cerr << "Impossibile avviare la finestra" << std::endl;
        return 1;
    }
    glfwMakeContextCurrent(window);

    glfwSetScrollCallback(window, mouseCallBack);
    glfwSetMouseButtonCallback(window, mouseButtonCallBack);
    glfwSetCursorPosCallback(window, cursorPosCallBack);

    glfwSwapInterval(1);                     // VSync
    glEnable(GL_DEPTH_TEST);                 // Controllo Profondità
    glClearColor(0.94f, 0.96f, 0.99f, 1.0f); // Colore di sfondo

    // Ciclo principale
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents(); // Legge eventi OS

        // Aggiorna dimensione finestra e aspetta se è ridotta a finestra (0,0)
        glfwGetFramebufferSize(window, &width, &height);
        if (width <= 0 || height <= 0)
        {
            glfwWaitEventsTimeout(0.1);
            continue;
        }
        // Usa tutta la finestra
        glViewport(0, 0, width, height);
        // Pulisce lo sfondo
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Imposta la telecamera
        const double aspect = static_cast<double>(width) / height;
        const double halfWidth = camera.zoom * std::max(1.0, aspect);
        const double halfHeight = camera.zoom * std::max(1.0, 1.0 / aspect);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -5.0, 5.0);

        // Ruota la scena
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotated(camera.rotX, 1.0, 0.0, 0.0); // Inclina la vista dall'alto
        glRotated(camera.rotZ, 0.0, 0.0, 1.0); // Ruota lateralmente per vedere la forma 3D
        // glTranslated(5.0, -5.0, 0.0);    // Centra la griglia [0, 10] x [0, 10] sull'origine

        // Assi
        glColor3f(0.45f, 0.45f, 0.48f);
        glLineWidth(3);
        glBegin(GL_LINES);
        glVertex3d(-max, 0, 0);
        glVertex3d(max, 0, 0);
        glVertex3d(0, max, 0);
        glVertex3d(0, -max, 0);
        glVertex3d(0, 0, max);
        glVertex3d(0, 0, -max);
        glEnd();

        // Freccette
        double h = max * 0.08;
        double w = max * 0.03;
        glBegin(GL_TRIANGLES);
        glVertex3d(max, 0, 0);
        glVertex3d(max - h, w, 0);
        glVertex3d(max - h, -w, 0);
        glVertex3d(0, max, 0);
        glVertex3d(w, max - h, 0);
        glVertex3d(-w, max - h, 0);
        glVertex3d(0, 0, max);
        glVertex3d(w, 0, max - h);
        glVertex3d(-w, 0, max - h);
        glEnd();
        glLineWidth(1);

        // Grafico
        double stepx = std::abs(d.x2 - d.x1) / triangles;
        double stepy = std::abs(d.y2 - d.y1) / triangles;
        glBegin(GL_TRIANGLES);
        for (double x = d.x1; x < d.x2; x += stepx)
        {
            for (double y = d.y1; y < d.y2; y += stepy)
            {
                double a = eval(x, y);
                double b = eval(x, y + stepy);
                double c = eval(x + stepx, y);
                double d = eval(x + stepx, y + stepy);

                if (std::isfinite(a) && std::isfinite(b) && std::isfinite(c))
                {
                    glColor3f(1.0f, 0.82f, 0.863f);
                    glVertex3d(x, y, a);
                    glVertex3d(x, y + stepy, b);
                    glVertex3d(x + stepx, y, c);
                }

                if (std::isfinite(b) && std::isfinite(d) && std::isfinite(c))
                {
                    glColor3f(1.0f, 0.737f, 0.702f);
                    glVertex3d(x, y + stepy, b);
                    glVertex3d(x + stepx, y + stepy, d);
                    glVertex3d(x + stepx, y, c);
                }
            }
        }
        glEnd();


        // Mostra
        glfwSwapBuffers(window);
    }

    // Terminazione
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}