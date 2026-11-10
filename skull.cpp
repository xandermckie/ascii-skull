// Spinning ASCII skull: orthographic sphere-tracing of a small SDF.
// Build: g++ -O2 -o skull skull.cpp    Run: ./skull   (Ctrl-C to quit; --once prints one frame)
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <thread>

struct V { float x, y, z; };
static V operator-(V a, V b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static float len(V a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
static float ell(V p, V c, V r) {  // approx ellipsoid distance
    return (len({(p.x - c.x) / r.x, (p.y - c.y) / r.y, (p.z - c.z) / r.z}) - 1) * std::min({r.x, r.y, r.z});
}
static float box(V p, V c, V h, float rad) {
    V q = {std::fabs(p.x - c.x) - h.x, std::fabs(p.y - c.y) - h.y, std::fabs(p.z - c.z) - h.z};
    return len({std::max(q.x, 0.f), std::max(q.y, 0.f), std::max(q.z, 0.f)}) +
           std::min(std::max({q.x, q.y, q.z}), 0.f) - rad;
}
static float smin(float a, float b, float k) {
    float h = std::max(k - std::fabs(a - b), 0.f) / k;
    return std::min(a, b) - h * h * k * 0.25f;
}

static float sdf(V p) {
    float d = ell(p, {0, 0.25f, -0.05f}, {0.85f, 0.95f, 1.0f});          // cranium
    d = smin(d, box(p, {0, -0.65f, 0.35f}, {0.4f, 0.22f, 0.4f}, 0.12f), 0.35f);  // jaw/face
    d = smin(d, ell(p, {0, -0.25f, 0.6f}, {0.6f, 0.4f, 0.45f}), 0.3f);   // cheekbones
    d = std::max(d, -ell(p, {-0.36f, 0.05f, 0.85f}, {0.26f, 0.28f, 0.3f}));  // eye sockets
    d = std::max(d, -ell(p, {0.36f, 0.05f, 0.85f}, {0.26f, 0.28f, 0.3f}));
    d = std::max(d, -ell(p, {0, -0.3f, 1.0f}, {0.1f, 0.17f, 0.2f}));      // nose
    for (int i = -3; i <= 3; i++)                                          // teeth grooves
        d = std::max(d, -box(p, {i * 0.11f, -0.78f, 0.82f}, {0.012f, 0.1f, 0.1f}, 0));
    d = std::max(d, -box(p, {0, -0.62f, 0.8f}, {0.5f, 0.012f, 0.12f}, 0));  // jaw line
    return d;
}

int main(int argc, char** argv) {
    const int W = 70, H = 34;
    const char* ramp = ".,-~:;=!*#$@";
    bool once = argc > 1 && !std::strcmp(argv[1], "--once");
    if (!once) std::printf("\x1b[2J\x1b[?25l");
    for (float a = once ? 0.0f : 0;; a += 0.07f) {
        float ca = std::cos(a), sa = std::sin(a);
        char buf[(W + 1) * H + 1];
        int n = 0;
        for (int j = 0; j < H; j++) {
            for (int i = 0; i < W; i++) {
                float u = (i - W / 2) / (W / 2.f) * 1.9f, v = -(j - H / 2) / (H / 2.f) * 1.35f;
                char c = ' ';
                float t = -2.5f;
                for (int s = 0; s < 60 && t < 2.5f; s++) {
                    // ray in view space, rotate into object space (spin about Y)
                    float w = -t; V p = {u * ca + w * sa, v, -u * sa + w * ca};
                    float d = sdf(p);
                    if (d < 0.003f) {
                        const float e = 0.01f;
                        V g = {sdf({p.x + e, p.y, p.z}) - sdf({p.x - e, p.y, p.z}),
                               sdf({p.x, p.y + e, p.z}) - sdf({p.x, p.y - e, p.z}),
                               sdf({p.x, p.y, p.z + e}) - sdf({p.x, p.y, p.z - e})};
                        float l = len(g) + 1e-6f;
                        // light from upper-left-front in view space, rotated to object space
                        V L = {-0.5f * ca + 0.7f * sa, 0.6f, 0.5f * sa + 0.7f * ca};
                        float b = (g.x * L.x + g.y * L.y + g.z * L.z) / l;
                        c = ramp[std::clamp((int)((b * 0.5f + 0.5f) * 11.99f), 0, 11)];
                        break;
                    }
                    t += d;
                }
                buf[n++] = c;
            }
            buf[n++] = '\n';
        }
        buf[n] = 0;
        if (!once) std::printf("\x1b[H");
        std::fputs(buf, stdout);
        if (once) return 0;
        std::fflush(stdout);
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }
}
