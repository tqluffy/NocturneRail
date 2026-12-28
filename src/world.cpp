#include "art.hpp"
namespace rail {
void track(Canvas &c, int cam, int y) {
    c.rect(0, y, W, 38, Black);
    c.h(0, y, W, 0xb5aa89);
    c.h(0, y + 3, W, 0x7b625c);
    for (int x = -cam % 27; x < W; x += 27) {
        c.rect(x, y + 5, 18, 7, 0x4a3438);
        c.h(x, y + 5, 19, 0x806050);
        c.rect(x + 4, y + 5, 3, 3, 0x282333);
        c.line(x, y + 12, x + 21, y + 34, 0x242032);
    }
}
static void steel(Canvas &c, int x, int y, int w, int h) {
    c.rect(x, y, w, h, Black);
    c.rect(x + 1, y + 1, w - 2, h - 2, 0x313345);
    c.h(x, y, w, 0x968174);
    c.h(x, y + 2, w, 0x514e55);
    for (int u = x + 5; u < x + w - 6; u += 16) {
        c.rect(u, y + 5, 3, 3, Black);
        c.h(u, y + 5, 2, 0x887666);
    }
}
static void lamp(Canvas &c, int x, int y, Ink col) {
    c.rect(x - 8, y - 2, 16, 5, Black);
    c.rect(x - 6, y, 12, 3, Pearl);
    for (int j = 0; j < 78; j++)
        c.wash(x - 5 - j / 2, y + 3 + j, 11 + j, 1, col, 35 - j / 3);
    c.glow(x, y, 52, col, 95);
    c.glow(x, y + 39, 63, col, 58, 90);
}
void fixture(Canvas &c, int x, int y, int type, float t) {
    if (type == 0) {
        c.rect(x - 21, y - 23, 42, 23, Black);
        c.rect(x - 20, y - 21, 40, 18, 0x935137);
        for (int j : {-15, 9}) {
            c.rect(x + j, y - 22, 5, 20, 0x493543);
            c.h(x + j, y - 21, 5, Gold);
        }
        c.h(x - 20, y - 16, 40, Black);
        c.rect(x - 4, y - 18, 8, 7, Gold);
        c.light(x, y - 18, Amber);
    } else if (type == 1) {
        c.rect(x - 9, y - 21, 18, 21, 0x755a47);
        c.rect(x - 7, y - 23, 13, 19, Pearl);
        for (int i = 0; i < 4; i++)
            c.h(x - 5, y - 19 + i * 3, 9, 0x614536);
        c.glow(x, y - 15, 29, Gold, 88);
    } else {
        c.rect(x - 15, y - 10, 30, 10, Black);
        c.line(x, y - 7, x + 9, y - 35, Bone);
        c.line(x + 1, y - 7, x + 10, y - 35, Dim);
        c.oval(x + 10, y - 36, 5, 4, Amber);
        c.light(x + 10, y - 36, Gold);
    }
    int j = ir(2 * sin(t * 4));
    c.line(x - 4, y - 49 + j, x, y - 45 + j, Gold);
    c.line(x, y - 45 + j, x + 4, y - 49 + j, Gold);
}
static void console(Canvas &c, int x, int y, int w, float t) {
    steel(c, x, y, w, 37);
    c.rect(x + 3, y + 4, w - 6, 15, 0x0a1520);
    for (int j = x + 11; j <= x + w - 10; j += 18) {
        c.ring(j, y + 12, 6, 6, 0xbf9571);
        c.line(j, y + 12, j + ir(4 * sin(j + t * 3)), y + 7, Gold);
        c.rect(j - 6, y + 23, 11, 8, 0x182132);
        c.light(j, y + 27, (j % 3) ? Ice : Amber, 97);
    }
}
void coach(Canvas &c, int x, int car, const Game &g, float t) {
    int w = car == 3 ? 210 : car == 0 ? 315 : 250;
    if (x > W + 25 || x + w < 0)
        return;
    bool on = g.r.lights && g.online(car);
    c.rect(x - 12, 210, w + 18, 64, 0x0a101a);
    c.rect(x, 153, w, 135, Black);
    c.grad(x + 4, 166, w - 8, 106, 0x141621, 0x4a3332);
    c.h(x, 153, w, 0xd3a076);
    steel(c, x + 3, 155, w - 6, 13);
    for (int j = 0; j < 4; j++)
        c.h(x + 4, 169 + j * 3, w - 8, j == 1 ? 0x775044 : 0x281e28);
    for (int j = 0; j < 3; j++) {
        int u = x + 16 + j * (w - 20) / 3, v = (w - 39) / 3;
        c.rect(u - 3, 183, v + 6, 48, Black);
        c.grad(u, 186, v, 40, 0x142238, 0x52667b);
        c.line(u + 3, 216, u + 26, 186, 0x817e85);
        c.line(u + 6, 216, u + 29, 186, 0x817e85);
        if (g.r.driving)
            for (int i = 0; i < 6; i++) {
                int a = (i * 23 + int(g.r.distance * .2f)) % (v - 8);
                c.h(u + v - a - 8, 192 + i * 6, 8, i == 3 ? Gold : Dim);
            }
        c.rect(u + v / 2, 186, 3, 40, Black);
        c.h(u, 209, v, 0x192534);
        c.h(u - 3, 229, v + 6, 0x917365);
    }
    if (car == 0) {
        for (int j = 0; j < 3; j++) {
            int a = x + 12 + j * 28;
            c.rect(a, 195, 22, 76, 0x233242);
            c.oval(a + 11, 196, 11, 6, 0x576575);
            c.rect(a, 212, 22, 7, 0x713d3a);
            c.v(a + 4, 199, 65, 0x6a6a71);
            c.v(a + 16, 200, 61, 0x121d2a);
        }
        console(c, x + 132, 233, 64, t);
        for (int j = 0; j < 3; j++) {
            c.curve(x + 187, 244, x + 252, 270, x + 243 + j * 4, 177, Black, 255, 3);
        }
        steel(c, x + 218, 213, 68, 57);
        for (int j = 0; j < 10; j++)
            c.h(x + 226, 222 + j * 4, 50, Black);
    } else if (car == 1) {
        for (int j = 0; j < 3; j++) {
            int u = x + 17 + j * 42;
            steel(c, u, 248, 39, 25);
            c.rect(u + 2, 250, 35, 19, 0x644332);
            c.line(u + 3, 250, u + 34, 268, Gold);
            c.line(u + 3, 268, u + 34, 250, 0x997257);
        }
        steel(c, x + 139, 240, 94, 10);
        c.rect(x + 144, 250, 5, 24, Black);
        c.rect(x + 223, 250, 5, 24, Black);
        for (int j = 0; j < 4; j++)
            c.chain(x + 151 + j * 15, 169, x + 151 + j * 15, 200 + j * 6, 3, Black, 0x926744);
        c.rect(x + 181, 228, 27, 12, 0x254557);
        c.h(x + 181, 227, 28, Gold);
    } else if (car == 2) {
        for (int j = 0; j < 3; j++) {
            int u = x + 12 + j * 60;
            c.rect(u, 237, 12, 36, 0x301b22);
            c.rect(u + 1, 236, 9, 21, 0x8c3b39);
            c.rect(u + 10, 256, 32, 9, 0x753437);
            c.h(u + 9, 256, 33, 0xb26143);
            c.rect(u + 34, 265, 6, 9, Black);
        }
        c.rect(x + 185, 179, 46, 94, 0x281c28);
        c.box(x + 188, 182, 40, 90, 0x94785e);
        c.rect(x + 193, 191, 30, 35, 0x28455b);
        c.h(x + 213, 239, 10, Gold);
        if (g.r.archivePart == 1) {
            c.rect(x + 93, 210, 32, 19, Black);
            c.box(x + 94, 211, 30, 17, 0x93654b);
            for (int v : {x + 102, x + 116}) {
                c.ring(v, 219, 5, 5, Bone);
                c.line(v, 219, v + ir(4 * sin(t * 6)), 219 + ir(4 * cos(t * 6)), Gold);
            }
            c.light(x + 109, 225, g.r.voicePlayed ? Ice : Amber, 138);
        }
    } else if (car == Clinic) {
        for (int u : {x + 23, x + 147}) {
            steel(c, u, 255, 76, 10);
            c.rect(u + 2, 250, 71, 7, 0xb3cbc4);
            c.rect(u + 7, 247, 18, 5, Bone);
            for (int j : {4, 66})
                c.rect(u + j, 265, 4, 9, Black);
            c.v(u + 59, 214, 38, Bone);
            c.h(u + 48, 214, 12, Bone);
            c.rect(u + 46, 216, 9, 15, 0x419995);
            c.curve(u + 50, 232, u + 38, 244, u + 43, 252, Dim);
        }
        c.rect(x + 99, 193, 43, 38, 0x243747);
        c.rect(x + 116, 199, 10, 25, 0xe56b59);
        c.rect(x + 108, 207, 26, 9, 0xe56b59);
    } else if (car == Kitchen) {
        steel(c, x + 19, 238, 212, 36);
        for (int i = 0; i < 7; i++) {
            int u = x + 34 + i * 30;
            c.v(u, 177, 21, Black);
            c.oval(u, 199, 6, 8, 0x9b5b42);
            c.ring(u, 198, 6, 8, Gold);
            c.oval(u, 247, 4, 4, Black);
            c.dot(u + 1, 245, Amber);
        }
        for (int u : {x + 42, x + 95}) {
            c.oval(u, 235, 21, 4, Amber);
            c.oval(u, 224, 18, 10, 0x59626c);
            c.h(u - 21, 220, 42, Bone);
            c.glow(u, 235, 26, Amber, on ? 112 : 0);
            if (on)
                for (int j = 0; j < 7; j++) {
                    int a = int(t * 15 + j * 6) % 36;
                    c.oval(u + ir(5 * sin(t * 3 + j)), 217 - a, 3 + a / 7, 4, 0xbddede, 90 - 2 * a);
                }
        }
        for (int i = 0; i < 6; i++)
            c.oval(x + 160 + 9 * i, 233, 6, 5, i % 2 ? 0xce5627 : 0xe4ae51);
    } else if (car == Ward) {
        wardCar(c, g, x, t);
    } else if (car == Greenhouse) {
        gardenCar(c, g, x, t);
    } else if (car == Radio || car == Still) {
        serviceCar(c, x, car, g, t);
    } else if (freight(car)) {
        for (int j = 0; j < 4; j++) {
            int u = x + 19 + j * 56;
            c.chain(u + 18, 170, u + 18, 205, 3, Black, 0x967654);
            for (int row = 0; row < 2; row++) {
                int h = 246 - row * 30;
                if (g.r.contract != car && row * 4 + j >= g.r.supply[car] + g.r.cargo[car]) {
                    c.h(u, h + 25, 46, 0x816556);
                    c.v(u, h - 4, 30, 0x765d52);
                    continue;
                }
                c.rect(u, h, 46, 26, 0x251725);
                c.rect(u + 2, h + 2, 42, 21, g.r.contract == car ? 0x476878 : 0x936042);
                c.line(u + 3, h + 2, u + 41, h + 22, Gold);
                c.line(u + 3, h + 22, u + 41, h + 2, 0x402a31);
                for (int a : {6, 35})
                    c.rect(u + a, h + 1, 4, 24, 0x382e37);
                if (g.r.contract == car)
                    c.light(u + 23, h + 13, Ice);
            }
        }
    } else if (sleeper(car)) {
        for (int u : {x + 24, x + 142}) {
            c.rect(u, 189, 4, 85, Black);
            c.rect(u + 81, 189, 4, 85, Black);
            for (int h : {216, 253}) {
                steel(c, u, h, 86, 10);
                c.rect(u + 4, h - 6, 77, 7, 0x476281);
                c.rect(u + 5, h - 10, 20, 8, Bone);
                c.rect(u + 41, h - 9, 35, 12, 0x93423e);
                c.h(u + 41, h - 5, 35, Gold);
            }
            int resident = g.bedOwner(car, u == x + 24 ? 0 : 1);
            if (resident)
                c.text(u + 38, 185, g.person(resident).c_str(), Gold, 12, Align::Center);
            for (int j = 0; j < 7; j++)
                c.h(u + 69, 220 + j * 8, 14, 0x86604c);
        }
    } else {
        console(c, x + 115, 229, 85, t);
        c.rect(x + 48, 232, 9, 38, 0x683939);
        c.rect(x + 52, 255, 27, 8, 0x693339);
        c.rect(x + 58, 263, 8, 10, Black);
        c.ring(x + 140, 225, 12, 12, 0x986542);
        c.line(x + 140, 225, x + 149, 216, Gold);
        c.poly({{x + w, 189}, {x + w + 22, 228}, {x + w + 22, 279}, {x + w, 279}}, 0x351f2a);
        c.light(x + w + 20, 242, Gold, 413);
    }
    // Riveted nameplates, brake piping and roof vents.
    for (int j = 0; j < 2; j++) {
        int u = x + 24 + j * (w - 85);
        c.rect(u, 145, 37, 8, 0x151729);
        c.h(u - 2, 144, 41, 0x665863);
        for (int k = 2; k < 34; k += 4)
            c.v(u + k, 146, 6, 0x484353);
    }
    if (car == 3) {
        c.rect(x + 114, 125, 24, 28, Black);
        c.rect(x + 110, 123, 32, 6, 0x28222a);
        c.h(x + 110, 123, 32, 0xb68969);
        c.v(x + 116, 129, 16, 0x584b4d);
        for (int j = 0; j < 30; j++) {
            float f = fmodf(t * 10 + j * 1.7f, 34.f);
            c.oval(x + 126 - ir(f * 2 + sin(f) * 3), 121 - ir(1.25f * f), 5 + ir(f * .56f), 4 + ir(f * .22f),
                   0x101726, 96 - ir(f * 2));
        }
    }
    {
        int u = x + w / 2;
        c.rect(u - 33, 153, 66, 14, Black);
        c.box(u - 32, 154, 64, 12, 0x82523c);
        const char *codes[] = {"PWR", "FIX", "PAX", "CAB", "MED", "GAL", "SL1",
                               "FR1", "FR2", "SL2", "RAD", "H2O", "GRN", "ISO"};
        static_assert(std::size(codes) == Cars);
        auto n = std::string(g.r.count - g.carIndex(car) < 10 ? "0" : "") +
                 std::to_string(g.r.count - g.carIndex(car)) + " " + codes[car];
        c.micro(u, 158, n.c_str(), g.online(car) ? Gold : Dim, Align::Center);
    }
    c.curve(x + 2, 165, x + w / 2, 209, x + w - 3, 167, Black, 231, 2);
    for (int z = x + 14; z < x + w - 12; z += 12)
        c.dot(z, 180, 0x92765a);
    for (int u : {x + 6, x + w - 10}) {
        c.rect(u - 3, 166, 8, 106, Black);
        c.v(u, 173, 92, 0x75544a);
    }
    for (int u : {x + 49, x + w - 43}) {
        c.rect(u - 31, 284, 63, 13, Black);
        for (int i : {-16, 16}) {
            c.oval(u + i, 297, 13, 13, Black);
            c.ring(u + i, 297, 10, 10, 0x534751);
            c.oval(u + i, 297, 4, 4, 0x594747);
        }
        c.h(u - 19, 297, 39, 0x706057);
    }
    steel(c, x, 274, w, 14);
    c.rect(x + 1, 278, w - 2, 4, 0x943a32);
    c.h(x, 278, w, 0xf19955);
    if (g.r.hook[car] <= 40)
        c.light(x + w - 6, 268, Blood, 280);
    if (car == 0 && g.fitted(0)) {
        c.light(x + 247, 238, Ice, 296);
        c.glow(x + 247, 238, 48, Ice, 92);
    }
    if (car == 3 && g.fitted(4)) {
        c.rect(x + 64, 208, 34, 20, Black);
        c.micro(x + 81, 215, "AUTO", Ice, Align::Center);
    }
    if (car == 2 && g.fitted(1))
        for (int j = 0; j < 15; j++) {
            int a = x + 24 + 8 * j, b = 228 - j % 4 * 2;
            c.v(a, b, 233 - b, Bone);
            c.oval(a, b, 4, 2, 0x80bc82);
        }
    if (on) {
        lamp(c, x + 65, 173, Gold);
        lamp(c, x + w - 55, 173, Gold);
    } else
        c.wash(x, 162, w, 111, 0x010512, 151);
    if (g.r.condition[car] < 60)
        c.light(x + 17, 173, Blood);
    if (g.r.fire == car) {
        Dice d{91};
        int u = x + w / 2;
        for (int j = 0; j < 28; j++) {
            int rise = int(t * 70 + j * 31) % 105;
            int a = u + ir(sin(t * 7 + j) * 18) + d.range(-28, 28);
            c.oval(a, 252 - rise, 7 + rise / 11, 12, 0x171b27, 194 - rise);
            if (rise < 68)
                c.oval(a, 255 - rise, 12 - rise / 6, 21 - rise / 5, rise < 28 ? 0xffd36a : 0xe94324,
                       245 - rise * 2);
        }
        c.glow(u, 233, 125, 0xff4713, 170);
        c.glow(u, 252, 57, Gold, 152);
    }
}
static void yard(Canvas &c, int cam, const Game &g, float t) {
    auto &r = g.r;
    Dice d{uint32_t(r.station * 766)};
    for (int x = -cam % 250; x < W + 100; x += 250) {
        int h = r.station == 5 ? 64 : 121;
        if (r.station == 3) {
            tree(c, x, Ground, 224, 0x201122, x);
            tree(c, x + 63, Ground, 153, 0x341329, x + 41);
        } else {
            steel(c, x, h, 11, Ground - h);
            c.rect(x - 14, h - 8, 40, 9, Black);
            c.curve(x, h, x + 106, h + 72, x + 250, h, Black, 255, 2);
            c.curve(x, h + 9, x + 109, h + 70, x + 250, h + 9, Black);
            for (int j = 0; j < 5; j++)
                c.h(x - 5, h + 12 + j * 18, 21, Black);
            if (r.station == 2 || r.station == 5) {
                steel(c, x, h + 22, 250, 12);
                for (int j = 0; j < 7; j++)
                    c.chain(x + 31 * j, h + 34, x + 31 * j, h + d.range(46, 96), 3, Black, 0x916555);
            }
        }
        for (int j = 0; j < 50; j++) {
            int u = x + d.range(0, 249);
            c.line(u, 274, u + d.range(-6, 6), 274 - d.range(4, 29), r.station == 3 ? 0x742638 : 0x152033);
        }
    }
    if (r.station == 1 || r.station == 5) {
        for (int k = 0; k < 4; k++) {
            int x = 104 + k * 475 - cam;
            c.rect(x, 93, 74, 28, Black);
            c.box(x + 2, 95, 70, 24, 0xb49059);
            c.v(x + 8, 68, 25, Black);
            c.v(x + 66, 68, 25, Black);
            c.text(x + 37, 100, g.name(r.station).c_str(), Gold, 12, Align::Center);
        }
    }
    track(c, cam, Ground);
    steel(c, -cam, Ground, 1050, 16);
    for (int i = 0; i < 14; i++) {
        int x = i * 80 - cam;
        for (int j = 0; j < 4; j++)
            c.line(x + 7 * j, 284, x + 7 * j + 4, 279, 0xe49a4c);
        c.rect(x, 290, 14, 35, Black);
        c.line(x, 315, x + 41, 290, Black);
    }
    for (auto a : g.platforms()) {
        int x = a.x - cam;
        steel(c, x, a.y, a.w, 12);
        c.h(x, a.y, a.w, r.station == 4 ? Ice : Gold);
        for (int u : {x + 9, x + a.w - 12}) {
            c.rect(u, a.y + 12, 4, Ground - a.y - 12, Black);
            c.v(u, a.y + 15, Ground - a.y - 15, 0x765350);
        }
        c.line(x + 13, a.y + 41, x + a.w - 12, a.y + 12, Black);
        if (r.station == 4)
            for (int j = 0; j < 13; j++)
                c.v(x + d.range(0, a.w), a.y + 12, d.range(2, 17), 0x82b9cb);
    }
    if (g.waitingRoom()) {
        int v = 301 - cam;
        c.rect(v - 21, 204, 42, 70, Black);
        c.grad(v - 17, 208, 34, 64, 0x16333b, 0x486468);
        c.v(v, 206, 68, Black);
        c.rect(v - 9, 219, 18, 5, Ice);
        c.rect(v - 3, 213, 6, 17, Ice);
        c.glow(v, 221, 43, Ice, 120);
        c.light(v, 261, Teal);
    }
    if (r.station == 3) {
        for (int i = 0; i < 68; i++) {
            int x = 438 + int(mix(i) % 123) - cam, y = 270 - int(fmodf(t * 31 + mix(i) % 88, 81));
            c.dot(x, y, Blood);
            if (i % 7 == 0)
                c.glow(x, y, 13, Blood, 81);
        }
    }
    if (r.station == 2) {
        c.rect(445 - cam, 270, 50, 6, Amber);
        c.glow(470 - cam, 266, 66, Blood, 170);
    }
    signal(c, 68 - cam, Ground, false);
    c.micro(68 - cam, 181, "07", Pearl, Align::Center);
    if (r.relay) {
        int u = 951 - cam;
        c.rect(u - 29, 202, 58, 72, 0x0b0c16);
        c.oval(u, 202, 29, 24, 0x0b0c16);
        c.ring(u, 203, 27, 23, 0x917466);
        c.rect(u - 25, 203, 50, 71, 0x0b0c16);
        c.glow(u, 250, 48, Teal, 137);
        c.light(u, 197, Ice);
        c.text(u, 213,
               (r.station == 5  ? g.tr(L"支线", L"Spur")
                : r.station < 3 ? g.tr(L"矿井", L"Mine")
                                : g.tr(L"泵房", L"Pump")),
               Bone, 12, Align::Center);
    }
    if (!r.looted)
        fixture(c, g.cacheX() - cam, Ground, 0, t);
    if (!g.finalStop()) {
        if (!r.read)
            fixture(c, g.noteX() - cam, g.height(g.noteX()), 1, t);
        if (!r.relay)
            fixture(c, 824 - cam, g.height(824), 2, t);
        if (r.step == 1 && r.relay && !r.archivePart) {
            int u = 824 - cam;
            int top = g.height(824) - 57;
            c.rect(u - 15, top, 30, 57, Black);
            c.grad(u - 12, top + 4, 24, 51, 0xce7842, 0x2a1829);
            c.light(u, top, Gold);
            c.oval(u, top + 24, 5, 6, Black);
            c.rect(u - 6, top + 4, 12, 16, Black);
            c.glow(u, top + 20, 42, Amber, 136);
        }
        if (r.station == 3 && r.relay) {
            c.light(824 - cam, 183, Gold);
            c.text(824 - cam, 154, g.tr(L"苗圃", L"Nursery"), Gold, 12, Align::Center);
        }
        if (r.station == 4 && r.relay) {
            c.light(824 - cam, 195, Ice);
            c.text(824 - cam, 166, g.tr(L"冰原", L"Icefield"), Ice, 12, Align::Center);
        }
        signal(c, 887 - cam, g.height(824), !r.relay);
        if (!((r.crew | r.dead | r.left | r.lost) & (1 << r.station)) && !r.refused) {
            if (g.page == Page::Recruit) {
                c.glow(523, 249, 80, Gold, 77);
                actor(c, 523, Ground, -1, 0, r.station, 0, t);
            } else {
                actor(c, 623 - cam, Ground, -1, 0, r.station, 0, t);
                if (g.page == Page::Play)
                    c.micro(623 - cam, 215, "...", Gold, Align::Center, 1, 2);
            }
        }
    } else {
        signal(c, 470 - cam, Ground, true);
        signal(c, 816 - cam, Ground, true);
        if (g.activeBoss()) {
            inspector(c, 643 - cam, g, t);
            if (!r.expose)
                fixture(c, g.bossLamp() - cam, Ground, 2, t);
        } else
            fixture(c, 930 - cam, Ground, 2, t);
    }
    for (auto m : r.mobs)
        if (m.hp > 0)
            beast(c, ir(m.x) - cam, Ground, m.kind, t, m.wind > 0);
}
void world(Canvas &c, const Game &g, float t) {
    if (g.branch == 6) {
        mirrorScene(c, g, t);
        return;
    }
    if (g.r.roof) {
        roofScene(c, g, t);
        return;
    }
    auto &r = g.r;
    auto &p = r.p;
    bool live = g.page == Page::Play;
    bool inspection = g.page == Page::Inquiry || g.page == Page::Evidence;
    int focus = ir(p.x);
    bool cargoView = g.page == Page::Hold || g.page == Page::Berths || g.page == Page::Coupler;
    if (!r.outside && (g.page == Page::CarControl || g.page == Page::Fleet || cargoView)) {
        int id = g.page == Page::Fleet && g.choice < r.count ? r.order[g.choice] : g.selected;
        focus = g.carX(g.page == Page::Coupler ? g.fault : id) + 125;
    }
    if (!r.outside && (g.page == Page::Team || g.page == Page::Profile || g.page == Page::Testimony ||
                       g.page == Page::Audit || g.page == Page::Expel))
        focus = ir(r.staff[g.guest].x);
    if (!r.outside && g.wardPage())
        focus = g.carX(Ward) + 125;
    if (!r.outside && g.page >= Page::Garden)
        focus = g.carX(Greenhouse) + 125;
    if (!r.outside && g.page == Page::Dispatch && g.carIndex(Radio) >= 0)
        focus = g.carX(Radio) + 125;
    if (!r.outside && g.page == Page::Reservoir && g.carIndex(Still) >= 0)
        focus = g.carX(Still) + 125;
    bool deck = !r.outside && (g.page == Page::Fleet || g.page == Page::CarControl || g.page == Page::Depot ||
                               g.page == Page::Dispatch || g.page == Page::Reservoir ||
                               g.page >= Page::Garden || g.wardPage() || cargoView);
    int cam =
        inspection ? g.carX(Coach) - 430 : clampi(focus - (live ? 320 : 465), deck ? -335 : 0, g.cameraMax());
    if (live)
        cam = g.viewX();
    if (g.page == Page::Returnee)
        cam = 308;
    float scroll = cam + r.distance * .13f;
    int zone = r.driving ? r.dest : r.station;
    if (!g.branch || inspection)
        landscape(c, t, scroll, zone, false);
    if (g.branch == 7 && !inspection)
        roundsScene(c, g, cam, t);
    else if (g.branch == 5 && !inspection)
        seedScene(c, g, cam, t);
    else if (g.branch == 4 && !inspection)
        icefield(c, g, cam, t);
    else if (g.branch && !inspection)
        underground(c, g, cam, t);
    else if (r.outside && r.station == Ridge && !inspection)
        ridgeScene(c, g, cam, t);
    else if (r.outside && r.station == Hub && !inspection)
        hubScene(c, g, cam, t);
    else if (r.outside && g.southern() && !inspection)
        desertScene(c, g, cam, t);
    else if (r.outside && g.east() && !inspection)
        eastScene(c, g, cam, t);
    else if (r.outside && g.northern() && !inspection)
        northScene(c, g, cam, t);
    else if (r.outside && !inspection)
        yard(c, cam, g, t);
    else {
        track(c, cam + int(r.distance), 309);
        for (int i = 0; i < r.count; i++) {
            int id = r.order[i];
            if (r.split && g.behind(id) != bool(r.rear))
                continue;
            coach(c, g.carX(id) - cam, id, g, t);
        }
        if (g.calling()) {
            int x = g.doorX() - cam;
            c.glow(x, 222, 52, r.towChoice == 1 ? Amber : Ice, 152 + ir(55 * sin(t * 6)));
            for (int k = 0; k < 3; k++) {
                int size = (int(t * 35) + k * 9) % 28;
                c.ring(x, 222, size, size, Gold, 210 - 7 * size);
            }
        }
        if (r.split) {
            int x = g.junctionX() - cam;
            c.rect(x - 7, 249, 14, 27, Black);
            c.oval(x, 257, 9, 9, 0x755150);
            c.ring(x, 257, 6, 6, Gold);
            c.chain(x, 259, x + (r.rear ? 46 : -46), 307, 4, Black, 0x966547);
            c.light(x, 246, Blood, 220 + ir(60 * sin(t * 7)));
            if (r.rear)
                c.micro(x - 30, 201, "E", Gold, Align::Center, 1, 2);
        }
        if (r.cut) {
            int u = g.faultX() - cam;
            c.curve(u - 37, 181, u, 190, u - 7, 224, Black, 255, 3);
            c.curve(u + 36, 181, u + 3, 190, u + 5, 223, Black, 255, 3);
            c.light(u, 225, Amber, 280);
            c.glow(u, 217, 49, Blood, 107);
            for (int j = 0; j < 17; j++) {
                int a = int(53 * t + 13 * j) % 44;
                c.line(u + ir(sin(j * 4.f) * a * .54f), 223 + a, u + ir(sin(j * 4.f) * (a + 4) * .54f), 226 + a,
                       Gold, 219 - a * 4);
            }
        }
        for (int j = 1; j <= CrewLimit; j++)
            if (!inspection && g.aboard(j)) {
                auto &staff = r.staff[j];
                if (r.split && g.stranded(j) != bool(r.rear))
                    continue;
                int x = ir(staff.x) - cam;
                int dx = g.carX(g.post(j)) + (g.inWard(j) ? (j == r.companion ? 180 : 60) : 21 + 17 * j) -
                         ir(staff.x);
                if (r.cut && j == 4 && g.working(4))
                    dx = g.faultX() - ir(staff.x);
                if (r.split)
                    dx = 0;
                if (g.stranded(j)) {
                    c.light(x, 222, Blood, 212 + ir(68 * sin(t * 6)));
                    c.text(x, 200, g.person(j), Pearl, 12, Align::Center);
                }
                actor(c, x, Ground, dx > 0 ? 1 : -1, abs(dx) > 2 ? sin(t * 14) : 0, j,
                      staff.duty == Rest ? 2 : 0, t);
                if (g.onProject(j) && abs(dx) < 3) {
                    int px = x + (j % 2 ? 6 : -6);
                    c.glow(px, 258, 15, Gold, 101);
                    for (int k = 0; k < 4; k++) {
                        int a = int(t * 49 + k * 5 + j * 7) % 19;
                        c.line(px, 258, px + a * (k % 3 - 1) / 2, 258 - a, Gold, 200 - a * 10);
                    }
                }
                if (abs(dx) < 3 && staff.duty == Rest)
                    c.micro(x, 226, "ZZ", Dim, Align::Center);
                if (abs(dx) < 3 && !g.inWard(j) && staff.duty == Watch)
                    c.light(x - 6, 252, Amber, 114);
            }
        if (!inspection && r.caseState == 1 && !r.observing)
            actor(c, g.carX(Coach) + 155 - cam, Ground, -1, 0, (r.crew & 2) ? 1 : 2, 0, t);
        if (g.shadeX > 0) {
            int u = ir(g.shadeX) - cam;
            for (int j = 0; j < 6; j++) {
                int k = u - 23 + 9 * j;
                c.oval(k, 249 + ir(5 * sin(t * 5 + j)), 8, 22, 0x060c16, 199);
                c.oval(k, 217 + ir(8 * cos(t * 4 + j)), 6, 10, Black);
                c.curve(k, 218, u, 262, k + ir(9 * sin(t * 7 + j)), 274, Black, 255, 4);
                c.h(k - 3, 218 + ir(8 * cos(t * 4 + j)), 4, g.glare ? Gold : Blood);
            }
            c.glow(u, 244, 55, g.glare ? Gold : Blood, 55 + g.glare);
            c.h(u - 27, 196, 54, Black);
            c.h(u - 27, 196, g.glare * 54 / 180, Ice);
        }
        if (live && r.driving) {
            int u = 670 - int(r.distance * .31f) % 810;
            c.rect(u, 19, 8, 307, Black);
            c.rect(u - 23, 63, 52, 6, Black);
            c.light(u, 56, Blood);
            c.glow(603, 242, 99, Gold, 62);
        }
    }
    if (!inspection && g.boxVisible()) {
        auto box = g.boxPos();
        int bx = box.x - cam, by = box.y;
        c.glow(bx, by - 8, 31, Ice, 72 + ir(sin(t * 4) * 22));
        c.rect(bx - 9, by - 13, 18, 13, Black);
        c.rect(bx - 8, by - 12, 16, 10, 0x674c41);
        c.rect(bx - 8, by - 12, 16, 3, 0xb08865);
        for (int offset : {-6, 5})
            c.rect(bx + offset, by - 12, 2, 11, 0x38535b);
        c.h(bx - 8, by - 10, 16, Ice);
        c.rect(bx - 2, by - 7, 5, 2, Gold);
        c.rect(bx, by - 8, 1, 5, Gold);
        c.light(bx, by - 13, Ice, 133);
    }
    if (r.outside && r.kite > 0 && !g.branch && !inspection)
        kite(c, g, cam, t);
    if (g.page == Page::Returnee)
        return;
    if (inspection) {
        weather(c, t, g.cfg.snow * 32, r.speed, zone);
        return;
    }
    int x = ir(p.x) - cam, y = ir(p.y);
    if (g.page == Page::Family)
        x = 1085 - cam;
    if (g.page == Page::Recruit) {
        x = 461;
        y = Ground;
    }
    c.glow(x, y - 24, 58, Gold, 39);
    if (r.lamp)
        for (int i = 0; i < 130; i++) {
            int a = i / 4;
            c.wash(x + p.face * (i + 12), y - 20 - a, 1, 2 * a + 1, 0xffd188, (130 - i) / 3);
        }
    if (g.branch != 7 && g.branch != 5 && g.page != Page::Family && r.outside && g.helper(Scout) &&
        g.page != Page::Recruit && g.sand.car < 0) {
        int id = g.helper(Scout);
        int u = std::max(36, ir(p.x) - 41);
        if (g.branch == 3 && u > 385 && u < 625)
            u = ir(p.x) < 520 ? 371 : 651;
        bool diving = g.branch == 2 && !r.pump && u >= 145;
        int foot = diving ? std::max(172, y) : Ground;
        if (g.branch == 2 && u > 737 && u < 775)
            foot = 132;
        if (g.branch == 1 && u >= 573 && u < 600 && r.wall < 3)
            u = 558;
        actor(c, u - cam, foot, 1, abs(p.vx) > 3 ? sin(t * 15) : 0, id, diving ? 4 : 0, t);
    }
    if (!live)
        actor(c, x, y, g.page == Page::Recruit ? 1 : p.face, 0, 0, 0, t);
    else if (!r.inv || (r.inv / 7) % 2 == 0)
        actor(c, x, y, p.face,
              abs(p.vy) > 2   ? .9f
              : abs(p.vx) > 6 ? sin(t * 19)
                              : 0,
              0,
              g.swim          ? 4
              : g.climb       ? 3
              : r.attack > 25 ? 1
              : r.dodge       ? 2
                              : 0,
              t);
    if (r.outside && g.southern())
        desertFront(c, g, cam, t);
    if (r.outside && !g.branch)
        eastOverlay(c, g, cam, t);
    if (live && g.combat.fireFlash > 0) {
        c.line(x, y - 21, x + ir(g.combat.reach * g.combat.aimX), y - 21 + ir(g.combat.reach * g.combat.aimY),
               r.ranged == 2 ? Ice : Gold);
        c.glow(x + ir(19 * g.combat.aimX), y - 21 + ir(19 * g.combat.aimY), 35, Amber, 172);
    }
    if (live && r.inv > 82)
        c.wash(0, 0, W, H, Blood, 29);
    if (g.branch) {
        if (g.branch == 2 && !r.pump)
            underwater(c, cam, t);
        return;
    }
    if (r.outside) {
        for (int i = 0; i < 60; i++) {
            int u = i * 22 - 2 * cam;
            int h = 302 + int(mix(i) % 17);
            c.line(u, h, u + 10, h - 9, 0x192135);
            c.line(u, h, u - 5, h - 15, Black);
            c.v(u, h, 21, Black);
        }
    }
    weather(c, t, g.cfg.snow * (r.outside ? 113 : 32), r.speed, zone);
}
} // namespace rail
