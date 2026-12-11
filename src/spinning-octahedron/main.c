#include <GL/glut.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define NUM_STARS 780
#define NUM_WAVES 6
#define WAVE_SEGMENTS 72

typedef struct {
    float x, y, z;
    float size;
    float phase;
    float speed;
} Star;

typedef struct {
    float radius;
    float tilt_x;
    float tilt_y;
    float tilt_z;
    float speed;
    float phase;
} GravityWave;

static float angle_x = 0.0f;
static float angle_y = 0.0f;
static float sim_time = 0.0f;
static bool wireframe = false;
static bool show_waves = true;

static Star stars[NUM_STARS];
static GravityWave waves[NUM_WAVES];

static const float vertices[6][3] = {
    { 0.0f,  1.2f,  0.0f}, /* top */
    { 0.0f, -1.2f,  0.0f}, /* bottom */
    { 1.0f,  0.0f,  0.0f}, /* +X */
    {-1.0f,  0.0f,  0.0f}, /* -X */
    { 0.0f,  0.0f,  1.0f}, /* +Z */
    { 0.0f,  0.0f, -1.0f}  /* -Z */
};

static const int faces[8][3] = {
    {0, 4, 2}, {0, 2, 5}, {0, 5, 3}, {0, 3, 4},
    {1, 2, 4}, {1, 5, 2}, {1, 3, 5}, {1, 4, 3}
};

static const float colors[8][3] = {
    {0.95f, 0.25f, 0.35f},
    {0.95f, 0.60f, 0.15f},
    {0.95f, 0.90f, 0.25f},
    {0.25f, 0.85f, 0.45f},
    {0.20f, 0.75f, 0.90f},
    {0.35f, 0.45f, 0.95f},
    {0.75f, 0.35f, 0.95f},
    {0.95f, 0.40f, 0.75f}
};

static float randf(float min_val, float max_val) {
    return min_val + ((float)rand() / (float)RAND_MAX) * (max_val - min_val);
}

static void init_scene(void) {
    srand(42);
    for (int i = 0; i < NUM_STARS; i++) {
        float theta = randf(0.0f, 2.0f * (float)M_PI);
        float phi = acosf(randf(-1.0f, 1.0f));
        float dist = randf(12.0f, 34.0f);
        stars[i].x = dist * sinf(phi) * cosf(theta);
        stars[i].y = dist * sinf(phi) * sinf(theta);
        stars[i].z = dist * cosf(phi);
        stars[i].size = randf(1.2f, 3.2f);
        stars[i].phase = randf(0.0f, 2.0f * (float)M_PI);
        stars[i].speed = randf(1.5f, 4.5f);
    }

    for (int i = 0; i < NUM_WAVES; i++) {
        waves[i].radius = 1.4f + (float)i * 0.65f;
        waves[i].tilt_x = randf(-75.0f, 75.0f);
        waves[i].tilt_y = randf(0.0f, 180.0f);
        waves[i].tilt_z = randf(-45.0f, 45.0f);
        waves[i].speed = 0.025f + 0.004f * (float)(i % 3);
        waves[i].phase = (float)i * 1.05f;
    }
}

static void draw_stars(void) {
    glPushMatrix();
    glRotatef(sim_time * 2.0f, 0.05f, 1.0f, 0.02f);
    glDepthMask(GL_FALSE);

    for (int i = 0; i < NUM_STARS; i++) {
        float twinkle = 0.55f + 0.45f * sinf(sim_time * stars[i].speed + stars[i].phase);
        glPointSize(stars[i].size);
        glBegin(GL_POINTS);
        glColor4f(0.85f + 0.15f * twinkle, 0.90f + 0.10f * twinkle, 1.0f, twinkle);
        glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        glEnd();
    }

    glDepthMask(GL_TRUE);
    glPopMatrix();
}

static void draw_gravity_waves(void) {
    if (!show_waves) return;

    glDepthMask(GL_FALSE);
    for (int w = 0; w < NUM_WAVES; w++) {
        float r = waves[w].radius;
        float norm = (r - 1.4f) / 4.2f;
        float alpha = (1.0f - norm) * 0.75f;
        if (alpha <= 0.02f) continue;

        glPushMatrix();
        glRotatef(waves[w].tilt_x + sim_time * 10.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(waves[w].tilt_y + sim_time * 14.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(waves[w].tilt_z, 0.0f, 0.0f, 1.0f);

        glLineWidth(1.8f);
        glBegin(GL_LINE_LOOP);
        for (int s = 0; s < WAVE_SEGMENTS; s++) {
            float theta = (2.0f * (float)M_PI * (float)s) / (float)WAVE_SEGMENTS;
            /* Quadrupole-like h+/hx tidal distortion traveling along the ring */
            float ripple = 0.16f * sinf(2.0f * theta - sim_time * 5.0f + waves[w].phase);
            float z_wave = 0.14f * cosf(3.0f * theta + sim_time * 3.5f + waves[w].phase);
            float rr = r + ripple;
            float glow = 0.5f + 0.5f * sinf(theta + sim_time * 2.0f);
            glColor4f(0.25f + 0.35f * glow, 0.75f + 0.20f * glow, 1.0f, alpha);
            glVertex3f(rr * cosf(theta), rr * sinf(theta), z_wave);
        }
        glEnd();
        glPopMatrix();
    }
    glDepthMask(GL_TRUE);
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -6.0f);

    draw_stars();
    draw_gravity_waves();

    glPushMatrix();
    glRotatef(angle_x, 1.0f, 0.0f, 0.0f);
    glRotatef(angle_y, 0.0f, 1.0f, 0.0f);

    glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 8; i++) {
        glColor4f(colors[i][0], colors[i][1], colors[i][2], 0.95f);
        for (int j = 0; j < 3; j++) {
            glVertex3fv(vertices[faces[i][j]]);
        }
    }
    glEnd();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glPopMatrix();

    glutSwapBuffers();
}

static void timer(int value) {
    (void)value;
    sim_time += 0.016f;
    angle_x += 0.7f;
    angle_y += 1.1f;
    if (angle_x >= 360.0f) angle_x -= 360.0f;
    if (angle_y >= 360.0f) angle_y -= 360.0f;

    for (int w = 0; w < NUM_WAVES; w++) {
        waves[w].radius += waves[w].speed;
        if (waves[w].radius > 5.6f) {
            waves[w].radius = 1.4f;
            waves[w].tilt_x = randf(-75.0f, 75.0f);
            waves[w].tilt_y = randf(0.0f, 180.0f);
            waves[w].tilt_z = randf(-45.0f, 45.0f);
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

static void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

static void keyboard(unsigned char key, int x, int y) {
    (void)x;
    (void)y;
    if (key == 'w' || key == 'W') {
        wireframe = !wireframe;
    } else if (key == 'g' || key == 'G') {
        show_waves = !show_waves;
    } else if (key == 'q' || key == 'Q' || key == 27) {
        exit(0);
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Spinning Octahedron — Starry Gravity Waves");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);

    init_scene();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
