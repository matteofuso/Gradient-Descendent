#include <GLFW/glfw3.h>
#include <iostream>
#include <algorithm>
#include <cmath>

double eval(double x, double y)
{
    return std::sin(x) + std::cos(y);
}

double evaldx(double x, double y)
{
    return 2 * x;
}

double evaldy(double x, double y)
{
    return 2 * y;
}

int main(int argc, char **argv)
{
    int width = 0;
    int height = 0;
    double a, b, c, d;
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
        const double halfWidth = 1.6 * std::max(1.0, aspect);
        const double halfHeight = 1.6 * std::max(1.0, 1.0 / aspect);
        const double halfSize = 8.0; // Zoom: più è piccolo, più è vicina la telecamera
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity(); // Matrice di proiezione
        glOrtho(-halfSize * aspect, halfSize * aspect, -halfSize, halfSize, -200.0, 200.0);
        // Ruota la scena
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotated(-60.0, 1.0, 0.0, 0.0); // Inclina la vista dall'alto
        glRotated(-35.0, 0.0, 0.0, 1.0); // Ruota lateralmente per vedere la forma 3D
        glTranslated(5.0, -5.0, 0.0);    // Centra la griglia [0, 10] x [0, 10] sull'origine

        // Assi
        const double axisLen = 8.0;
        glLineWidth(2.0f); // Spessore della linea in pixel
        glBegin(GL_LINES);
        // Asse X (Rosso)
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex3d(-axisLen, 0.0, 0.0);
        glVertex3d(axisLen, 0.0, 0.0);

        // Asse Y (Verde)
        glColor3f(0.0f, 0.7f, 0.0f);
        glVertex3d(0.0, -axisLen, 0.0);
        glVertex3d(0.0, axisLen, 0.0);

        // Asse Z (Blu) - lo facciamo arrivare un po' sopra il taglio k
        glColor3f(0.0f, 0.0f, 1.0f);
        glVertex3d(0.0, 0.0, 0.0);
        glVertex3d(0.0, 0.0, 10.0);
        glEnd();
        glLineWidth(1.0f); // Ripristina lo spessore di default

        const double N = 3.0;  // Dominio [-N, N] x [-N, N]
        const double T = 20.0; // Risoluzione (più è alto, più è liscia la curva)
        const double step = N / T;
        const double k = 10.0; // Quota massima di taglio (z <= k)

        // 1. Attiva il piano di taglio hardware in cima a z = k (mantiene tutto ciò con -z + k >= 0)
        double clipEq[4] = {0.0, 0.0, -1.0, k};
        glClipPlane(GL_CLIP_PLANE0, clipEq);
        glEnable(GL_CLIP_PLANE0);

        // 2. Disegna la parabola usando + step
        glBegin(GL_TRIANGLES);
        for (double i = -N; i < N; i += step)
        {
            for (double j = -N; j < N; j += step)
            {
                double iNext = i + step;
                double jNext = j + step;

                double a = eval(i, j);
                double b = eval(i, jNext);
                double c = eval(iNext, j);
                double d = eval(iNext, jNext);

                if (std::isfinite(a) && std::isfinite(b) && std::isfinite(c))
                {
                    glColor3f(1.0f, 0.82f, 0.863f);
                    glVertex3d(i, j, a);
                    glVertex3d(i, jNext, b);
                    glVertex3d(iNext, j, c);
                }

                if (std::isfinite(b) && std::isfinite(d) && std::isfinite(c))
                {
                    glColor3f(1.0f, 0.737f, 0.702f);
                    glVertex3d(i, jNext, b);
                    glVertex3d(iNext, jNext, d);
                    glVertex3d(iNext, j, c);
                }
            }
        }
        glEnd();

        // 3. Disattiva il piano di taglio prima di disegnare gli assi
        glDisable(GL_CLIP_PLANE0);

        // Mostra
        glfwSwapBuffers(window);
    }

    // Terminazione
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}