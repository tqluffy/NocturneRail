#pragma once
#include "game.hpp"
#include "scene.hpp"
namespace rail {
struct Layout {
    int x, y, w, spacing, n;
};
Layout layout(const Game &g);
void render(Canvas &c, const Game &g, float t);
void roundsScene(Canvas &, const Game &, int, float);
void wardCar(Canvas &, const Game &, int, float);
void gardenCar(Canvas &, const Game &, int, float);
void seedScene(Canvas &, const Game &, int, float);
void icefield(Canvas &, const Game &, int, float);
void underground(Canvas &c, const Game &g, int cam, float t);
void underwater(Canvas &c, int cam, float t);
void kite(Canvas &c, const Game &g, int cam, float t);
void ridgeScene(Canvas &, const Game &, int, float);
void winchGauge(Canvas &, const Game &, float);
void tideStation(Canvas &, const Game &, float);
void hubScene(Canvas &, const Game &, int, float);
void pointsDiagram(Canvas &, const Game &, float);
void desertScene(Canvas &c, const Game &g, int cam, float t);
void desertFront(Canvas &c, const Game &g, int cam, float t);
void desertEnding(Canvas &c, const Game &g, float t);
void servicePanel(Canvas &c, const Game &g, float t);
void serviceCar(Canvas &c, int x, int car, const Game &g, float t);
void sunrise(Canvas &c, const Game &g, float t);
void eastScene(Canvas &c, const Game &g, int cam, float t);
void eastOverlay(Canvas &c, const Game &g, int cam, float t);
void northScene(Canvas &c, const Game &g, int cam, float t);
void mirrorScene(Canvas &, const Game &, float);
void roofScene(Canvas &, const Game &, float);
void world(Canvas &c, const Game &g, float t);
void actor(Canvas &c, int x, int y, int face, float walk, int role, int pose, float t);
void beast(Canvas &c, int x, int y, int kind, float t, bool alert);
void inspector(Canvas &c, int x, const Game &g, float t);
void coach(Canvas &c, int x, int car, const Game &g, float t);
void fixture(Canvas &c, int x, int y, int type, float t);
void track(Canvas &c, int cam, int y);
} // namespace rail
