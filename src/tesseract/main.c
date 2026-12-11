#include <GL/glut.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define NUM_VERTS 16
#define NUM_EDGES 32
#define NUM_STARS 400

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
    float w_norm;
} Vec3W;

typedef struct {
    float x, y, z;
    float size;
    float phase;
    float speed;
} Star;

static Vec4 base_verts[NUM_VERTS];
static int edges[NUM_EDGES][2];
static Star stars[NUM_STARS];

static float angle = 0.0f;
static float view_rot_x = 18.0f;
static float view_rot_y = 25.0f;
static bool paused = false;
static bool show_stars = true;

static float randf(float min_val, float max_val) {
    return min_val + ((float)rand() / (float)RAND_MAX) * (max_val - min_val);
}

static void init_tesseract(void) {
    for (int i = 0; i < NUM_VERTS; i++) {
        base_verts[i].x = (i & 1) ? 1.0f : -1.0f;
        base_verts[i].y = (i & 2) ? 1.0f : -1.0f;
        base_verts[i].z = (i & 4) ? 1.0f : -1.0f;
        base_verts[i].w = (i & 8) ? 1.0f : -1.0f;
    }

    int idx = 0;
    for (int i = 0; i < NUM_VERTS; i++) {
        for (int j = i + 1; j < NUM_VERTS; j++) {
            int diff = i ^ j;
            /* Connected if vertices differ in exactly one 4D coordinate */
            if (diff && (diff & (diff - 1)) == 0) {
                edges[idx][0] = i;
                edges[idx][1] = j;
                idx++;
            }
        }
    }

    srand(113);
    for (int i = 0; i < NUM_STARS; i++) {
        float theta = randf(0.0f, 2.0f * (float)M_PI);
        float phi = acosf(randf(-1.0f, 1.0f));
        float dist = randf(12.0f, 34.0f);
        stars[i].x = dist * sinf(phi) * cosf(theta);
        stars[i].y = dist * sinf(phi) * sinf(theta);
        stars[i].z = dist * cosf(phi);
        stars[i].size = randf(1.0f, 2.6f);
        stars[i].phase = randf(0.0f, 2.0f * (float)M_PI);
        stars[i].speed = randf(1.5f, 4.0f);
    }
}

static Vec4 rotate_xy(Vec4 v, float a) {
    float c = cosf(a), s = sinf(a);
    Vec4 out = v;
    out.x = v.x * c - v.y * s;
    out.y = v.x * s + v.y * c;
    return out;
}

static Vec4 rotate_zw(Vec4 v, float a) {
    float c = cosf(a), s = sinf(a);
    Vec4 out = v;
    out.z = v.z * c - v.w * s;
    out.w = v.z * s + v.w * c;
    return out;
}

static Vec4 rotate_xw(Vec4 v, float a) {
    float c = cosf(a), s = sinf(a);
    Vec4 out = v;
    out.x = v.x * c - v.w * s;
    out.w = v.x * s + v.w * c;
    return out;
}

static void draw_stars(void) {
    if (!show_stars) return;
    glPushMatrix();
    glRotatef(angle * 4.0f, 0.1f, 1.0f, 0.05f);
    glDepthMask(GL_FALSE);
    for (int i = 0; i < NUM_STARS; i++) {
        float twinkle = 0.45f + 0.55f * sinf(angle * stars[i].speed + stars[i].phase);
        glPointSize(stars[i].size);
        glBegin(GL_POINTS);
        glColor4f(0.80f, 0.88f, 1.0f, twinkle * 0.75f);
        glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glPopMatrix();
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -5.8f);

    draw_stars();

    glRotatef(view_rot_x, 1.0f, 0.0f, 0.0f);
    glRotatef(view_rot_y, 0.0f, 1.0f, 0.0f);

    Vec3W projected[NUM_VERTS];
    const float distance_4d = 2.6f;
    const float scale_3d = 2.2f;

    for (int i = 0; i < NUM_VERTS; i++) {
        Vec4 r = rotate_xy(base_verts[i], angle * 0.6f);
        r = rotate_zw(r, angle);
        r = rotate_xw(r, angle * 0.45f);

        float w_proj = 1.0f / (distance_4d - r.w);
        projected[i].x = r.x * w_proj * scale_3d;
        projected[i].y = r.y * w_proj * scale_3d;
        projected[i].z = r.z * w_proj * scale_3d;
        projected[i].w_norm = (r.w + 1.5f) / 3.0f;
        if (projected[i].w_norm < 0.0f) projected[i].w_norm = 0.0f;
        if (projected[i].w_norm > 1.0f) projected[i].w_norm = 1.0f;
    }

    glLineWidth(2.2f);
    glBegin(GL_LINES);
    for (int e = 0; e < NUM_EDGES; e++) {
        Vec3W a = projected[edges[e][0]];
        Vec3W b = projected[edges[e][1]];

        glColor4f(0.20f + 0.75f * a.w_norm, 0.85f - 0.35f * a.w_norm, 1.0f, 0.90f);
        glVertex3f(a.x, a.y, a.z);

        glColor4f(0.20f + 0.75f * b.w_norm, 0.85f - 0.35f * b.w_norm, 1.0f, 0.90f);
        glVertex3f(b.x, b.y, b.z);
    }
    glEnd();

    glPointSize(7.5f);
    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_VERTS; i++) {
        float w = projected[i].w_norm;
        glColor4f(0.35f + 0.65f * w, 0.95f - 0.30f * w, 1.0f, 1.0f);
        glVertex3f(projected[i].x, projected[i].y, projected[i].z);
    }
    glEnd();

    glutSwapBuffers();
}

static void timer(int value) {
    (void)value;
    if (!paused) {
        angle += 0.015f;
        view_rot_y += 0.25f;
        if (view_rot_y >= 360.0f) view_rot_y -= 360.0f;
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
    if (key == ' ') {
        paused = !paused;
    } else if (key == 'r' || key == 'R') {
        angle = 0.0f;
        view_rot_x = 18.0f;
        view_rot_y = 25.0f;
    } else if (key == 's' || key == 'S') {
        show_stars = !show_stars;
    } else if (key == 'q' || key == 'Q' || key == 27) {
        exit(0);
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("4D Hypercube (Tesseract)");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);

    init_tesseract();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
